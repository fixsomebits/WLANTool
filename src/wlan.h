// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Native Wifi API wrapper (wlanapi.dll)
// Copyright (c) 2026 Markus Debus
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "profilexml.h"

struct WlanInterface {
    GUID guid{};
    std::wstring description;   // e.g. "Intel(R) Wi-Fi 6 AX201 160MHz"
    std::wstring alias;         // connection name as used by netsh, e.g. "WLAN" / "Wi-Fi"
    std::wstring ShortName() const { return alias.empty() ? description : alias; }
    std::wstring Display() const { return alias.empty() ? description : alias + L" (" + description + L")"; }
};

struct InstalledProfile {
    size_t ifIndex = 0;         // index into the interface list
    std::wstring name;
    DWORD flags = 0;            // WLAN_PROFILE_USER / WLAN_PROFILE_GROUP_POLICY
    std::wstring xml;           // as read (with plain text key if elevated)
    ProfileInfo info;
};

class WlanClient {
public:
    WlanClient() = default;
    ~WlanClient() { Close(); }
    WlanClient(const WlanClient&) = delete;
    WlanClient& operator=(const WlanClient&) = delete;

    DWORD Open();
    void  Close();
    bool  IsOpen() const { return h_ != nullptr; }

    DWORD EnumInterfaces(std::vector<WlanInterface>& out);
    DWORD EnumProfileNames(const GUID& itf, std::vector<std::pair<std::wstring, DWORD>>& out);
    DWORD GetProfileXml(const GUID& itf, const std::wstring& name, bool plainKey, std::wstring& xml, DWORD* flags);
    DWORD SetProfile(const GUID& itf, const std::wstring& xml, bool perUser, bool overwrite, std::wstring& reason);
    DWORD DeleteProfile(const GUID& itf, const std::wstring& name);

    // reads all profiles of all interfaces; problems are appended to 'errors' (one per line)
    DWORD LoadAll(const std::vector<WlanInterface>& ifs, bool plainKey,
                  std::vector<InstalledProfile>& out, std::vector<std::wstring>& errors);

private:
    HANDLE h_ = nullptr;
};

#ifndef WLAN_PROFILE_GROUP_POLICY
#define WLAN_PROFILE_GROUP_POLICY 0x00000001
#endif
#ifndef WLAN_PROFILE_USER
#define WLAN_PROFILE_USER 0x00000002
#endif
#ifndef WLAN_PROFILE_GET_PLAINTEXT_KEY
#define WLAN_PROFILE_GET_PLAINTEXT_KEY 0x00000004
#endif
