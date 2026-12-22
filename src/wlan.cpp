// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Native Wifi API wrapper (wlanapi.dll)
// Copyright (c) 2026 Markus Debus
//
// The API calls correspond to the netsh commands:
//   netsh wlan export profile key=clear  -> WlanGetProfile(WLAN_PROFILE_GET_PLAINTEXT_KEY)
//   netsh wlan add profile user=current  -> WlanSetProfile(WLAN_PROFILE_USER)
//   netsh wlan delete profile            -> WlanDeleteProfile
#include <winsock2.h>
#include <windows.h>
#include <iphlpapi.h>
#include <netioapi.h>
#include <wlanapi.h>
#include "wlan.h"
#include "lang.h"
#include "util.h"

DWORD WlanClient::Open()
{
    if (h_) return ERROR_SUCCESS;
    DWORD negotiated = 0;
    HANDLE h = nullptr;
    DWORD r = WlanOpenHandle(2, nullptr, &negotiated, &h);
    if (r == ERROR_SUCCESS) h_ = h;
    return r;
}

void WlanClient::Close()
{
    if (h_) {
        WlanCloseHandle(h_, nullptr);
        h_ = nullptr;
    }
}

DWORD WlanClient::EnumInterfaces(std::vector<WlanInterface>& out)
{
    out.clear();
    if (!h_) return ERROR_INVALID_HANDLE;
    PWLAN_INTERFACE_INFO_LIST list = nullptr;
    DWORD r = WlanEnumInterfaces(h_, nullptr, &list);
    if (r != ERROR_SUCCESS) return r;
    for (DWORD i = 0; i < list->dwNumberOfItems; ++i) {
        const WLAN_INTERFACE_INFO& ii = list->InterfaceInfo[i];
        WlanInterface w;
        w.guid = ii.InterfaceGuid;
        w.description = ii.strInterfaceDescription;
        NET_LUID luid{};
        if (ConvertInterfaceGuidToLuid(&ii.InterfaceGuid, &luid) == NO_ERROR) {
            wchar_t alias[NDIS_IF_MAX_STRING_SIZE + 1] = {};
            if (ConvertInterfaceLuidToAlias(&luid, alias, ARRAYSIZE(alias)) == NO_ERROR)
                w.alias = alias;
        }
        out.push_back(w);
    }
    WlanFreeMemory(list);
    return ERROR_SUCCESS;
}

DWORD WlanClient::EnumProfileNames(const GUID& itf, std::vector<std::pair<std::wstring, DWORD>>& out)
{
    out.clear();
    if (!h_) return ERROR_INVALID_HANDLE;
    PWLAN_PROFILE_INFO_LIST list = nullptr;
    DWORD r = WlanGetProfileList(h_, &itf, nullptr, &list);
    if (r != ERROR_SUCCESS) return r;
    for (DWORD i = 0; i < list->dwNumberOfItems; ++i)
        out.emplace_back(list->ProfileInfo[i].strProfileName, list->ProfileInfo[i].dwFlags);
    WlanFreeMemory(list);
    return ERROR_SUCCESS;
}

DWORD WlanClient::GetProfileXml(const GUID& itf, const std::wstring& name, bool plainKey, std::wstring& xml, DWORD* flags)
{
    xml.clear();
    if (!h_) return ERROR_INVALID_HANDLE;
    LPWSTR p = nullptr;
    DWORD f = plainKey ? WLAN_PROFILE_GET_PLAINTEXT_KEY : 0;
    DWORD access = 0;
    DWORD r = WlanGetProfile(h_, &itf, name.c_str(), nullptr, &p, &f, &access);
    if (r != ERROR_SUCCESS) return r;
    if (p) {
        xml = p;
        WlanFreeMemory(p);
    }
    if (flags) *flags = f;
    return ERROR_SUCCESS;
}

DWORD WlanClient::SetProfile(const GUID& itf, const std::wstring& xml, bool perUser, bool overwrite, std::wstring& reason)
{
    reason.clear();
    if (!h_) return ERROR_INVALID_HANDLE;
    std::wstring x = PrepareXmlForImport(xml);
    DWORD reasonCode = 0;
    DWORD r = WlanSetProfile(h_, &itf, perUser ? WLAN_PROFILE_USER : 0, x.c_str(), nullptr,
                             overwrite ? TRUE : FALSE, nullptr, &reasonCode);
    if (r != ERROR_SUCCESS && reasonCode != 0) {
        wchar_t buf[512] = {};
        if (WlanReasonCodeToString(reasonCode, ARRAYSIZE(buf), buf, nullptr) == ERROR_SUCCESS)
            reason = buf;
    }
    return r;
}

DWORD WlanClient::DeleteProfile(const GUID& itf, const std::wstring& name)
{
    if (!h_) return ERROR_INVALID_HANDLE;
    return WlanDeleteProfile(h_, &itf, name.c_str(), nullptr);
}

DWORD WlanClient::LoadAll(const std::vector<WlanInterface>& ifs, bool plainKey,
                          std::vector<InstalledProfile>& out, std::vector<std::wstring>& errors)
{
    out.clear();
    DWORD last = ERROR_SUCCESS;
    for (size_t i = 0; i < ifs.size(); ++i) {
        std::vector<std::pair<std::wstring, DWORD>> names;
        DWORD r = EnumProfileNames(ifs[i].guid, names);
        if (r != ERROR_SUCCESS) {
            errors.push_back(ifs[i].ShortName() + L": " + Win32ErrorText(r));
            last = r;
            continue;
        }
        for (auto& n : names) {
            InstalledProfile p;
            p.ifIndex = i;
            p.name = n.first;
            p.flags = n.second;
            DWORD f = 0;
            r = GetProfileXml(ifs[i].guid, n.first, plainKey, p.xml, &f);
            if (r != ERROR_SUCCESS) {
                errors.push_back(Fmt(T(S_LOG_PROFILE_ERR), n.first.c_str(), ifs[i].ShortName().c_str(),
                                     Win32ErrorText(r).c_str()));
                last = r;
            } else {
                p.flags |= f & (WLAN_PROFILE_USER | WLAN_PROFILE_GROUP_POLICY);
                p.info = ParseProfileXml(p.xml);
            }
            out.push_back(std::move(p));
        }
    }
    return last;
}
