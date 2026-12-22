// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - back up, restore and manage WLAN profiles
// Copyright (c) 2026 Markus Debus
// https://github.com/fixsomebits/WLANTool
#include <windows.h>
#include <shellapi.h>
#include <objbase.h>
#include <string>
#include <vector>
#include "cli.h"
#include "gui.h"
#include "lang.h"
#include "util.h"

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int nShow)
{
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    std::vector<std::wstring> args;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    for (int i = 1; argv && i < argc; ++i) args.push_back(argv[i]);
    if (argv) LocalFree(argv);

    std::wstring lang = IniGet(L"Language", L"auto");
    for (const auto& a : args) {
        std::wstring l = ToLower(a);
        if (l.compare(0, 6, L"/lang:") == 0 || l.compare(0, 6, L"-lang:") == 0) lang = l.substr(6);
    }
    LangInit(lang);

    bool cli = IsCliCommandLine(args);
    bool noElevate = false;
    for (const auto& a : args) {
        std::wstring l = ToLower(a);
        if (l == L"/noelevate" || l == L"-noelevate") noElevate = true;
    }
    // The window version asks for administrator rights at start, because only then the
    // passwords can be read in plain text. The command line keeps the rights it was
    // started with (an elevated restart would open a new console window).
    // /noelevate is passed on so that the program cannot restart itself in a loop.
    if (!cli && !noElevate && !IsElevated()) {
        std::wstring params;
        for (const auto& a : args) params += QuoteArg(a) + L" ";
        params += L"/noelevate";
        if (RestartSelf(true, params)) {
            CoUninitialize();
            return 0;
        }
        // prompt declined or not possible: continue without administrator rights
    }

    int rc = cli ? RunCli(args) : RunGui(inst, nShow);
    CoUninitialize();
    return rc;
}
