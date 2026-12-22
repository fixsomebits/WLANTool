// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - helper functions
// Copyright (c) 2026 Markus Debus
#pragma once
#include <windows.h>
#include <string>
#include <vector>

std::wstring Fmt(const wchar_t* fmt, ...);
std::string  ToUtf8(const std::wstring& s);
std::wstring FromUtf8(const std::string& s);
std::wstring ToLower(const std::wstring& s);
std::wstring Trim(const std::wstring& s);
bool         EqualsNoCase(const std::wstring& a, const std::wstring& b);

// files
bool         ReadFileBytes(const std::wstring& path, std::string& out);
bool         WriteFileBytes(const std::wstring& path, const std::string& data, DWORD* err = nullptr);
std::wstring DecodeText(const std::string& bytes);     // BOM / UTF-16 / UTF-8 / ANSI detection
std::wstring SanitizeFileName(const std::wstring& name);
std::wstring JoinPath(const std::wstring& dir, const std::wstring& name);
std::wstring FileNameOf(const std::wstring& path);
std::wstring FullPath(const std::wstring& path);
bool         DirExists(const std::wstring& path);
bool         FileExists(const std::wstring& path);
DWORD        CreateDirTree(const std::wstring& path); // ERROR_SUCCESS if it exists afterwards
std::vector<std::wstring> ListXmlFiles(const std::wstring& dir);

// system
std::wstring Win32ErrorText(DWORD err);
bool         IsElevated();
std::wstring ComputerName();
std::wstring TimeStampForFolder();   // 2026-12-18_0930
std::wstring TimeStampLog();         // 09:30:12
std::wstring ExePath();
bool         CopyToClipboard(HWND owner, const std::wstring& text);
bool         RestartSelf(bool elevated, const std::wstring& params);
std::wstring QuoteArg(const std::wstring& arg);   // quote one argument for a command line

// settings (WLANTool.ini next to the program, or %LOCALAPPDATA%\WLANTool)
std::wstring IniGet(const wchar_t* key, const wchar_t* def);
int          IniGetInt(const wchar_t* key, int def);
void         IniSet(const wchar_t* key, const std::wstring& value);
void         IniSetInt(const wchar_t* key, int value);
