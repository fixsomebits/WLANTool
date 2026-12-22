// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - command line mode
// Copyright (c) 2026 Markus Debus
#include "cli.h"
#include "lang.h"
#include "ops.h"
#include "util.h"
#include "resource.h"
#include <algorithm>

namespace {

class Console {
public:
    Console()
    {
        attached_ = AttachConsole(ATTACH_PARENT_PROCESS) != FALSE;
        out_ = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        isConsole_ = out_ && out_ != INVALID_HANDLE_VALUE && GetConsoleMode(out_, &mode);
        if (attached_ && isConsole_) Print(L"");   // the prompt was already printed by cmd.exe
    }
    bool HasOutput() const { return out_ && out_ != INVALID_HANDLE_VALUE; }
    void Print(const std::wstring& s)
    {
        if (!HasOutput()) return;
        std::wstring line = s + L"\r\n";
        DWORD w = 0;
        if (isConsole_)
            WriteConsoleW(out_, line.c_str(), (DWORD)line.size(), &w, nullptr);
        else {
            std::string u = ToUtf8(line);
            WriteFile(out_, u.data(), (DWORD)u.size(), &w, nullptr);
        }
    }
private:
    bool attached_ = false;
    bool isConsole_ = false;
    HANDLE out_ = nullptr;
};

struct Args {
    std::wstring command;   // list, export, import, delete, help
    std::wstring value;
    std::wstring adapter;
    bool clear = false, plainNames = false, subfolder = false, csv = false;
    bool user = false, overwrite = false;
    std::wstring unknown;
};

bool IsSwitch(const std::wstring& a) { return a.size() > 1 && (a[0] == L'/' || a[0] == L'-'); }

std::wstring SwitchName(const std::wstring& a)
{
    std::wstring s = ToLower(a.substr(a[1] == L'-' ? 2 : 1));
    size_t c = s.find(L':');
    return c == std::wstring::npos ? s : s.substr(0, c);
}

std::wstring SwitchValue(const std::wstring& a)
{
    size_t c = a.find(L':');
    return c == std::wstring::npos ? std::wstring() : a.substr(c + 1);
}

Args Parse(const std::vector<std::wstring>& v)
{
    Args a;
    for (size_t i = 0; i < v.size(); ++i) {
        const std::wstring& s = v[i];
        if (!IsSwitch(s)) {
            if (a.value.empty()) a.value = s;
            else if (a.unknown.empty()) a.unknown = s;
            continue;
        }
        std::wstring n = SwitchName(s);
        if (n == L"list" || n == L"export" || n == L"import" || n == L"delete") a.command = n;
        else if (n == L"?" || n == L"h" || n == L"help") a.command = L"help";
        else if (n == L"clear") a.clear = true;
        else if (n == L"plainnames") a.plainNames = true;
        else if (n == L"subfolder") a.subfolder = true;
        else if (n == L"csv") a.csv = true;
        else if (n == L"user") a.user = true;
        else if (n == L"overwrite") a.overwrite = true;
        else if (n == L"adapter") a.adapter = SwitchValue(s);
        else if (n == L"lang") { /* handled in main */ }
        else if (n == L"noelevate") { /* window version only, handled in main */ }
        else if (a.unknown.empty()) a.unknown = s;
    }
    return a;
}

} // namespace

bool IsCliCommandLine(const std::vector<std::wstring>& args)
{
    for (const auto& s : args) {
        if (!IsSwitch(s)) continue;
        std::wstring n = SwitchName(s);
        if (n == L"list" || n == L"export" || n == L"import" || n == L"delete" ||
            n == L"?" || n == L"h" || n == L"help")
            return true;
    }
    return false;
}

int RunCli(const std::vector<std::wstring>& args)
{
    Console con;
    Args a = Parse(args);

    if (a.command == L"help") {
        std::wstring text = std::wstring(L"FixSomeBits WLANTool ") + FSBW_VERSION_W + L"\r\n\r\n" + ToCrLf(T(S_CMDLINE_TEXT));
        if (con.HasOutput()) con.Print(text);
        else MessageBoxW(nullptr, text.c_str(), T(S_CMDLINE_TITLE), MB_OK | MB_ICONINFORMATION);
        return 0;
    }
    if (!a.unknown.empty()) {
        con.Print(Fmt(T(S_CLI_UNKNOWN), a.unknown.c_str()));
        return 2;
    }
    if ((a.command == L"export" || a.command == L"import" || a.command == L"delete") && a.value.empty()) {
        con.Print(ToCrLf(T(S_CMDLINE_TEXT)));
        return 2;
    }

    WlanClient wlan;
    DWORD r = wlan.Open();
    if (r != ERROR_SUCCESS) {
        con.Print(Fmt(T(S_MSG_WLANOPEN_FAIL), Win32ErrorText(r).c_str()));
        return 2;
    }
    std::vector<WlanInterface> ifs;
    r = wlan.EnumInterfaces(ifs);
    if (r != ERROR_SUCCESS || ifs.empty()) {
        con.Print(r != ERROR_SUCCESS ? Fmt(T(S_MSG_WLANOPEN_FAIL), Win32ErrorText(r).c_str()) : std::wstring(T(S_MSG_NOWLAN)));
        return 2;
    }

    // adapter filter
    std::vector<size_t> targets;
    for (size_t i = 0; i < ifs.size(); ++i)
        if (a.adapter.empty() || EqualsNoCase(ifs[i].alias, a.adapter) || EqualsNoCase(ifs[i].description, a.adapter))
            targets.push_back(i);
    if (targets.empty()) {
        con.Print(Fmt(T(S_CLI_ADAPTER_NOTFOUND), a.adapter.c_str()));
        return 2;
    }
    auto isTarget = [&](size_t i) {
        for (size_t t : targets) if (t == i) return true;
        return false;
    };

    bool elevated = IsElevated();
    std::vector<InstalledProfile> profiles;
    std::vector<std::wstring> errors;
    // plain text key: without permission Windows returns the key encrypted (no error)
    wlan.LoadAll(ifs, true, profiles, errors);
    for (const auto& e : errors) con.Print(e);

    LogFn log = [&](const std::wstring& s) { con.Print(s); };

    if (a.command == L"list" || a.command.empty()) {
        std::vector<std::vector<std::wstring>> rows;
        rows.push_back({ T(S_COL_ADAPTER), T(S_COL_PROFILE), T(S_COL_SSID), T(S_COL_AUTH), T(S_COL_SCOPE), T(S_COL_KEY) });
        for (const auto& p : profiles)
            if (isTarget(p.ifIndex))
                rows.push_back({ ifs[p.ifIndex].ShortName(), p.name, p.info.ssid, AuthText(p.info), ScopeText(p.flags),
                                 KeyText(p.info, a.clear) });
        if (rows.size() == 1) {
            con.Print(T(S_CLI_NOPROFILES));
            return 0;
        }
        std::vector<size_t> w(rows[0].size(), 0);
        for (const auto& r : rows)
            for (size_t c = 0; c < r.size(); ++c) w[c] = std::max(w[c], r[c].size());
        for (size_t i = 0; i < rows.size(); ++i) {
            std::wstring line;
            for (size_t c = 0; c < rows[i].size(); ++c) {
                line += rows[i][c];
                if (c + 1 < rows[i].size()) line += std::wstring(w[c] - rows[i][c].size() + 2, L' ');
            }
            con.Print(line);
            if (i == 0) {
                size_t total = 0;
                for (size_t c = 0; c < w.size(); ++c) total += w[c] + (c + 1 < w.size() ? 2 : 0);
                con.Print(std::wstring(total, L'-'));
            }
        }
        return 0;
    }

    if (a.command == L"export") {
        if (a.clear && !elevated) con.Print(T(S_CLI_NOADMIN));
        std::vector<const InstalledProfile*> sel;
        for (const auto& p : profiles)
            if (isTarget(p.ifIndex)) sel.push_back(&p);
        if (sel.empty()) {
            con.Print(T(S_CLI_NOPROFILES));
            return 2;
        }
        ExportOptions opt;
        opt.dir = a.value;
        opt.clear = a.clear;
        opt.plainNames = a.plainNames;
        opt.subfolder = a.subfolder;
        opt.csv = a.csv;
        ExportResult res = ExportProfiles(wlan, ifs, sel, opt, log);
        if (res.fatal != ERROR_SUCCESS) {
            con.Print(Fmt(T(S_MSG_CREATEDIR_FAIL), res.targetDir.c_str(), Win32ErrorText(res.fatal).c_str()));
            return 2;
        }
        con.Print(Fmt(T(S_LOG_EXPORT_DONE), res.ok, (int)sel.size(), res.targetDir.c_str()));
        return res.failed == 0 ? 0 : (res.ok > 0 ? 1 : 2);
    }

    if (a.command == L"import") {
        std::vector<std::wstring> files;
        if (DirExists(a.value)) files = ListXmlFiles(a.value);
        else if (FileExists(a.value)) files.push_back(a.value);
        if (files.empty()) {
            con.Print(Fmt(T(S_CLI_NOFILES), a.value.c_str()));
            return 2;
        }
        ImportOptions opt;
        opt.perUser = a.user;
        opt.overwrite = a.overwrite;
        int done = 0, skipped = 0, failed = 0;
        for (const auto& f : files) {
            ImportEntry e;
            if (!LoadImportFile(f, e)) {
                con.Print(Fmt(T(S_LOG_INVALID_FILE), f.c_str()));
                ++failed;
                continue;
            }
            ImportResult ir = ImportEntryTo(wlan, ifs, targets, profiles, e, opt, log);
            done += ir.done;
            skipped += ir.skipped;
            failed += ir.failed;
        }
        con.Print(Fmt(T(S_LOG_IMPORT_DONE), done, skipped, failed));
        return failed == 0 ? 0 : (done > 0 ? 1 : 2);
    }

    if (a.command == L"delete") {
        int done = 0, failed = 0;
        for (const auto& p : profiles) {
            if (!isTarget(p.ifIndex) || !EqualsNoCase(p.name, a.value)) continue;
            r = wlan.DeleteProfile(ifs[p.ifIndex].guid, p.name);
            if (r == ERROR_SUCCESS) {
                ++done;
                con.Print(Fmt(T(S_LOG_DELETED), p.name.c_str(), ifs[p.ifIndex].ShortName().c_str()));
            } else {
                ++failed;
                con.Print(Fmt(T(S_LOG_DELETE_ERR), p.name.c_str(), ifs[p.ifIndex].ShortName().c_str(),
                              Win32ErrorText(r).c_str()));
            }
        }
        if (done + failed == 0) {
            con.Print(T(S_CLI_NOPROFILES));
            return 2;
        }
        return failed == 0 ? 0 : (done > 0 ? 1 : 2);
    }
    return 2;
}
