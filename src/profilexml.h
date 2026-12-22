// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - reading WLAN profile XML (schema http://www.microsoft.com/networking/WLAN/profile/v1)
// Copyright (c) 2026 Markus Debus
#pragma once
#include <string>

struct ProfileInfo {
    bool valid = false;            // root element <WLANProfile> found
    std::wstring name;             // profile name
    std::wstring ssid;             // network name (from <name> or decoded <hex>)
    std::wstring connectionType;   // ESS / IBSS
    std::wstring connectionMode;   // auto / manual
    std::wstring authentication;   // open, WPA2PSK, WPA3SAE, ...
    std::wstring encryption;       // AES, TKIP, none, ...
    std::wstring keyType;          // passPhrase / networkKey
    std::wstring keyMaterial;      // plain text or encrypted (hex)
    bool hasKey = false;           // <sharedKey> present
    bool keyProtected = false;     // <protected>true</protected> -> encrypted (DPAPI, machine bound)
    bool useOneX = false;          // 802.1X / enterprise
    bool nonBroadcast = false;     // hidden network
};

ProfileInfo  ParseProfileXml(const std::wstring& xml);

// readable security text, e.g. "WPA2-Personal"
std::wstring AuthDisplay(const std::wstring& auth);
std::wstring EncDisplay(const std::wstring& enc);

// removes an encoding="..." attribute from the XML declaration: the profile is
// handed to WlanSetProfile as a UTF-16 string, a declared UTF-8 encoding would conflict
std::wstring PrepareXmlForImport(const std::wstring& xml);

// replaces the content of <keyMaterial> (for display)
std::wstring MaskKeyMaterial(const std::wstring& xml, const std::wstring& mask);

// converts lone LF to CRLF (for edit controls)
std::wstring ToCrLf(const std::wstring& s);
