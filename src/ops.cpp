// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - export / import / delete (shared by GUI and command line)
// Copyright (c) 2026 Markus Debus
#include "ops.h"
#include "lang.h"
#include "util.h"
#include <set>

// ---------------------------------------------------------------- display helpers

std::wstring AuthText(const ProfileInfo& i)
{
    if (EqualsNoCase(i.authentication, L"open")) return T(S_AUTH_OPEN);
    return AuthDisplay(i.authentication);
}

std::wstring KeyText(const ProfileInfo& i, bool show)
{
    if (!i.hasKey) return i.useOneX ? T(S_KEY_8021X) : T(S_KEY_OPEN);
    if (i.keyProtected) return T(S_KEY_ENCRYPTED);
    return show ? i.keyMaterial : std::wstring(L"\x2022\x2022\x2022\x2022\x2022\x2022\x2022\x2022");
}

std::wstring ModeText(const ProfileInfo& i)
{
    if (EqualsNoCase(i.connectionMode, L"auto")) return T(S_MODE_AUTO);
    if (EqualsNoCase(i.connectionMode, L"manual")) return T(S_MODE_MANUAL);
    return i.connectionMode;
}

std::wstring ScopeText(DWORD flags)
{
    if (flags & WLAN_PROFILE_GROUP_POLICY) return T(S_SCOPE_GPO);
    if (flags & WLAN_PROFILE_USER) return T(S_SCOPE_USER);
    return T(S_SCOPE_ALL);
}

bool ProfileExists(const std::vector<InstalledProfile>& installed, size_t ifIndex, const std::wstring& name)
{
    for (const auto& p : installed)
        if (p.ifIndex == ifIndex && EqualsNoCase(p.name, name)) return true;
    return false;
}

bool ProfileExistsAnywhere(const std::vector<InstalledProfile>& installed, const std::wstring& name)
{
    for (const auto& p : installed)
        if (EqualsNoCase(p.name, name)) return true;
    return false;
}

// ---------------------------------------------------------------- export

static std::wstring CsvField(const std::wstring& s)
{
    std::wstring r = L"\"";
    for (wchar_t c : s) {
        if (c == L'"') r += L'"';
        r += c;
    }
    return r + L"\"";
}

ExportResult ExportProfiles(WlanClient& wlan, const std::vector<WlanInterface>& ifs,
                            const std::vector<const InstalledProfile*>& sel,
                            const ExportOptions& opt, const LogFn& log)
{
    ExportResult res;
    res.targetDir = FullPath(opt.dir);
    if (opt.subfolder)
        res.targetDir = JoinPath(res.targetDir, SanitizeFileName(ComputerName() + L"_" + TimeStampForFolder()));

    DWORD r = CreateDirTree(res.targetDir);
    if (r != ERROR_SUCCESS) {
        res.fatal = r;
        return res;
    }

    std::set<std::wstring> used;
    std::wstring csv = std::wstring(T(S_CSV_HEADER)) + L"\r\n";

    for (const InstalledProfile* p : sel) {
        const WlanInterface& itf = ifs[p->ifIndex];
        std::wstring xml;
        DWORD flags = 0;
        r = wlan.GetProfileXml(itf.guid, p->name, opt.clear, xml, &flags);
        if (r != ERROR_SUCCESS) {
            log(Fmt(T(S_LOG_EXPORT_ERR), p->name.c_str(), Win32ErrorText(r).c_str()));
            ++res.failed;
            continue;
        }

        // file name like netsh: "<interface name>-<profile name>.xml"
        std::wstring base = SanitizeFileName(opt.plainNames ? p->name : itf.ShortName() + L"-" + p->name);
        if (used.count(ToLower(base)) && opt.plainNames)
            base = SanitizeFileName(p->name + L" (" + itf.ShortName() + L")");
        std::wstring unique = base;
        for (int n = 2; used.count(ToLower(unique)); ++n)
            unique = base + L" (" + std::to_wstring(n) + L")";
        used.insert(ToLower(unique));
        std::wstring fileName = unique + L".xml";
        std::wstring path = JoinPath(res.targetDir, fileName);

        DWORD werr = 0;
        if (!WriteFileBytes(path, ToUtf8(xml), &werr)) {
            log(Fmt(T(S_LOG_EXPORT_ERR), p->name.c_str(), Win32ErrorText(werr).c_str()));
            ++res.failed;
            continue;
        }
        ++res.ok;

        ProfileInfo info = ParseProfileXml(xml);
        std::wstring note;
        if (info.hasKey && info.keyProtected)
            note = std::wstring(L" ") + T(S_KEY_ENCRYPTED);
        log(Fmt(T(S_LOG_EXPORTED), p->name.c_str(), fileName.c_str(), note.c_str()));

        csv += CsvField(info.name.empty() ? p->name : info.name) + L";" + CsvField(info.ssid) + L";" +
               CsvField(AuthText(info)) + L";" + CsvField(EncDisplay(info.encryption)) + L";" +
               CsvField(KeyText(info, true)) + L";" + CsvField(ModeText(info)) + L";" +
               CsvField(ScopeText(p->flags | (flags & (WLAN_PROFILE_USER | WLAN_PROFILE_GROUP_POLICY)))) + L";" +
               CsvField(itf.Display()) + L";" + CsvField(fileName) + L"\r\n";
    }

    if (opt.csv && res.ok > 0) {
        res.csvPath = JoinPath(res.targetDir, T(S_CSV_NAME));
        std::string data = "\xEF\xBB\xBF" + ToUtf8(csv);   // UTF-8 with BOM for Excel
        DWORD werr = 0;
        if (WriteFileBytes(res.csvPath, data, &werr))
            log(Fmt(T(S_LOG_CSV), res.csvPath.c_str()));
        else {
            log(Fmt(T(S_LOG_EXPORT_ERR), T(S_CSV_NAME), Win32ErrorText(werr).c_str()));
            res.csvPath.clear();
        }
    }
    return res;
}

// ---------------------------------------------------------------- import

bool LoadImportFile(const std::wstring& path, ImportEntry& e)
{
    e = ImportEntry();
    e.path = path;
    std::string bytes;
    if (!ReadFileBytes(path, bytes)) {
        e.readError = true;
        e.status = Fmt(T(S_ST_ERROR), Win32ErrorText(GetLastError()).c_str());
        return false;
    }
    e.xml = DecodeText(bytes);
    e.info = ParseProfileXml(e.xml);
    if (!e.info.valid || e.info.name.empty()) {
        e.info.valid = false;
        e.status = T(S_ST_INVALID);
        return false;
    }
    return true;
}

ImportResult ImportEntryTo(WlanClient& wlan, const std::vector<WlanInterface>& ifs, const std::vector<size_t>& targets,
                           const std::vector<InstalledProfile>& installed, const ImportEntry& e,
                           const ImportOptions& opt, const LogFn& log)
{
    ImportResult res;
    std::wstring lastError;
    for (size_t t : targets) {
        const WlanInterface& itf = ifs[t];
        if (!opt.overwrite && ProfileExists(installed, t, e.info.name)) {
            ++res.skipped;
            log(Fmt(T(S_LOG_IMPORT_SKIP), e.info.name.c_str(), itf.ShortName().c_str()));
            continue;
        }
        std::wstring reason;
        DWORD r = wlan.SetProfile(itf.guid, e.xml, opt.perUser, opt.overwrite, reason);
        if (r == ERROR_SUCCESS) {
            ++res.done;
            log(Fmt(T(S_LOG_IMPORTED), e.info.name.c_str(), itf.ShortName().c_str(),
                    opt.perUser ? T(S_SCOPE_USER) : T(S_SCOPE_ALL)));
        } else if (r == ERROR_ALREADY_EXISTS && !opt.overwrite) {
            ++res.skipped;
            log(Fmt(T(S_LOG_IMPORT_SKIP), e.info.name.c_str(), itf.ShortName().c_str()));
        } else {
            ++res.failed;
            std::wstring err = Win32ErrorText(r);
            if (!reason.empty()) err = reason + L" - " + err;
            if (r == ERROR_ACCESS_DENIED && !IsElevated()) err += T(S_ACCESS_DENIED_HINT);
            lastError = err;
            log(Fmt(T(S_LOG_IMPORT_ERR), e.info.name.c_str(), itf.ShortName().c_str(), err.c_str()));
        }
    }
    int total = res.done + res.skipped + res.failed;
    if (res.failed == 0 && res.done > 0)
        res.status = T(S_ST_IMPORTED);
    else if (res.failed == 0 && res.skipped > 0)
        res.status = T(S_ST_SKIPPED);
    else if (res.failed > 0 && res.done > 0)
        res.status = Fmt(T(S_ST_PARTIAL), res.done, total);
    else if (res.failed > 0)
        res.status = Fmt(T(S_ST_ERROR), lastError.c_str());
    return res;
}
