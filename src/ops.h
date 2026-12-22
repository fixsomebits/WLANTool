// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - export / import / delete (shared by GUI and command line)
// Copyright (c) 2026 Markus Debus
#pragma once
#include <functional>
#include <string>
#include <vector>
#include "wlan.h"

using LogFn = std::function<void(const std::wstring&)>;

// ---- display helpers ----
std::wstring AuthText(const ProfileInfo& i);
std::wstring KeyText(const ProfileInfo& i, bool show);
std::wstring ModeText(const ProfileInfo& i);
std::wstring ScopeText(DWORD flags);

// ---- export ----
struct ExportOptions {
    std::wstring dir;
    bool clear = true;        // key=clear
    bool plainNames = false;  // Profile.xml instead of Adapter-Profile.xml
    bool subfolder = false;   // <dir>\<COMPUTER>_<date>
    bool csv = false;         // overview file
};

struct ExportResult {
    std::wstring targetDir;
    std::wstring csvPath;
    int ok = 0;
    int failed = 0;
    DWORD fatal = ERROR_SUCCESS;   // e.g. folder could not be created
};

ExportResult ExportProfiles(WlanClient& wlan, const std::vector<WlanInterface>& ifs,
                            const std::vector<const InstalledProfile*>& sel,
                            const ExportOptions& opt, const LogFn& log);

// ---- import ----
struct ImportEntry {
    std::wstring path;
    std::wstring xml;
    ProfileInfo info;
    std::wstring status;
    bool readError = false;
    bool resultSet = false;   // status shows the result of an import
};

bool LoadImportFile(const std::wstring& path, ImportEntry& e);

struct ImportOptions {
    bool perUser = false;     // user=current
    bool overwrite = true;
};

struct ImportResult {
    int done = 0, skipped = 0, failed = 0;   // counted per adapter
    std::wstring status;                     // summary text for the list
};

// targets: indices into ifs
ImportResult ImportEntryTo(WlanClient& wlan, const std::vector<WlanInterface>& ifs, const std::vector<size_t>& targets,
                           const std::vector<InstalledProfile>& installed, const ImportEntry& e,
                           const ImportOptions& opt, const LogFn& log);

bool ProfileExists(const std::vector<InstalledProfile>& installed, size_t ifIndex, const std::wstring& name);
bool ProfileExistsAnywhere(const std::vector<InstalledProfile>& installed, const std::wstring& name);
