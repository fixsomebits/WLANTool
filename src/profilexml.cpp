// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - reading WLAN profile XML
// Copyright (c) 2026 Markus Debus
//
// The profiles written by Windows have a simple, fixed structure, so a small
// tag scanner is sufficient (no MSXML dependency). Only the elements needed
// for display are read; the XML itself is passed to the WLAN API unchanged.
#include "profilexml.h"
#include "util.h"
#include <cwctype>

namespace {

const size_t npos = std::wstring::npos;

// position of "<tag" followed by '>', '/' or whitespace (also finds "<prefix:tag")
size_t FindOpenTag(const std::wstring& x, const std::wstring& tag, size_t from, size_t limit)
{
    size_t p = from;
    while (p < limit) {
        p = x.find(tag, p);
        if (p == npos || p >= limit) return npos;
        size_t start = p;
        // must be preceded by '<' or by "<prefix:"
        bool okStart = false;
        if (start > 0 && x[start - 1] == L'<') okStart = true;
        else if (start > 0 && x[start - 1] == L':') {
            size_t q = start - 1;
            while (q > 0 && (iswalnum(x[q - 1]) || x[q - 1] == L'_')) --q;
            if (q > 0 && x[q - 1] == L'<') okStart = true;
        }
        size_t after = p + tag.size();
        wchar_t c = after < x.size() ? x[after] : 0;
        if (okStart && (c == L'>' || c == L'/' || iswspace(c))) {
            size_t lt = x.rfind(L'<', p);
            return lt;
        }
        p = after;
    }
    return npos;
}

// element content of the first <tag> within [from, limit)
bool FindElement(const std::wstring& x, const std::wstring& tag, size_t from, size_t limit,
                 std::wstring* inner, size_t* innerBegin = nullptr, size_t* innerEnd = nullptr)
{
    if (limit > x.size()) limit = x.size();
    size_t lt = FindOpenTag(x, tag, from, limit);
    if (lt == npos) return false;
    size_t gt = x.find(L'>', lt);
    if (gt == npos || gt >= limit) return false;
    if (x[gt - 1] == L'/') {                       // <tag/>
        if (inner) inner->clear();
        if (innerBegin) *innerBegin = gt + 1;
        if (innerEnd) *innerEnd = gt + 1;
        return true;
    }
    size_t begin = gt + 1;
    // closing tag: "</tag>" or "</prefix:tag>"
    size_t p = begin;
    size_t end = npos;
    while (p < limit) {
        size_t c = x.find(L"</", p);
        if (c == npos || c >= limit) break;
        size_t nameStart = c + 2;
        size_t nameEnd = x.find(L'>', nameStart);
        if (nameEnd == npos) break;
        std::wstring n = Trim(x.substr(nameStart, nameEnd - nameStart));
        size_t colon = n.find(L':');
        if (colon != npos) n = n.substr(colon + 1);
        if (n == tag) { end = c; break; }
        p = nameEnd + 1;
    }
    if (end == npos) return false;
    if (inner) *inner = x.substr(begin, end - begin);
    if (innerBegin) *innerBegin = begin;
    if (innerEnd) *innerEnd = end;
    return true;
}

std::wstring Unescape(const std::wstring& s)
{
    std::wstring r;
    r.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] != L'&') { r += s[i]; continue; }
        size_t semi = s.find(L';', i);
        if (semi == npos || semi - i > 10) { r += s[i]; continue; }
        std::wstring ent = s.substr(i + 1, semi - i - 1);
        if (ent == L"amp") r += L'&';
        else if (ent == L"lt") r += L'<';
        else if (ent == L"gt") r += L'>';
        else if (ent == L"quot") r += L'"';
        else if (ent == L"apos") r += L'\'';
        else if (!ent.empty() && ent[0] == L'#') {
            unsigned long cp = (ent.size() > 1 && (ent[1] == L'x' || ent[1] == L'X'))
                ? wcstoul(ent.c_str() + 2, nullptr, 16) : wcstoul(ent.c_str() + 1, nullptr, 10);
            if (cp >= 0x10000 && cp <= 0x10FFFF) {
                cp -= 0x10000;
                r += (wchar_t)(0xD800 + (cp >> 10));
                r += (wchar_t)(0xDC00 + (cp & 0x3FF));
            } else if (cp > 0) {
                r += (wchar_t)cp;
            }
        } else { r += s.substr(i, semi - i + 1); }
        i = semi;
    }
    return r;
}

std::wstring Value(const std::wstring& x, const std::wstring& tag, size_t from, size_t limit)
{
    std::wstring v;
    if (!FindElement(x, tag, from, limit, &v)) return std::wstring();
    return Trim(Unescape(v));
}

std::wstring HexToSsid(const std::wstring& hex)
{
    std::string bytes;
    for (size_t i = 0; i + 1 < hex.size(); i += 2) {
        wchar_t h[3] = { hex[i], hex[i + 1], 0 };
        bytes += (char)wcstoul(h, nullptr, 16);
    }
    return FromUtf8(bytes);
}

} // namespace

ProfileInfo ParseProfileXml(const std::wstring& x)
{
    ProfileInfo pi;
    size_t root = FindOpenTag(x, L"WLANProfile", 0, x.size());
    if (root == npos) return pi;
    pi.valid = true;
    size_t n = x.size();

    // the profile name is the first <name> below the root (before <SSIDConfig>)
    size_t ssidCfgBegin = 0, ssidCfgEnd = 0;
    bool hasSsidCfg = FindElement(x, L"SSIDConfig", root, n, nullptr, &ssidCfgBegin, &ssidCfgEnd);
    size_t nameLimit = hasSsidCfg ? x.rfind(L'<', ssidCfgBegin - 1) : n;
    pi.name = Value(x, L"name", root + 1, nameLimit);

    if (hasSsidCfg) {
        size_t sb = 0, se = 0;
        if (FindElement(x, L"SSID", ssidCfgBegin, ssidCfgEnd, nullptr, &sb, &se)) {
            pi.ssid = Value(x, L"name", sb, se);
            if (pi.ssid.empty())
                pi.ssid = HexToSsid(Value(x, L"hex", sb, se));
        }
        pi.nonBroadcast = EqualsNoCase(Value(x, L"nonBroadcast", ssidCfgBegin, ssidCfgEnd), L"true");
    }
    pi.connectionType = Value(x, L"connectionType", root, n);
    pi.connectionMode = Value(x, L"connectionMode", root, n);

    size_t ab = 0, ae = 0;
    if (FindElement(x, L"authEncryption", root, n, nullptr, &ab, &ae)) {
        pi.authentication = Value(x, L"authentication", ab, ae);
        pi.encryption = Value(x, L"encryption", ab, ae);
        pi.useOneX = EqualsNoCase(Value(x, L"useOneX", ab, ae), L"true");
    }
    size_t kb = 0, ke = 0;
    if (FindElement(x, L"sharedKey", root, n, nullptr, &kb, &ke)) {
        pi.hasKey = true;
        pi.keyType = Value(x, L"keyType", kb, ke);
        pi.keyProtected = EqualsNoCase(Value(x, L"protected", kb, ke), L"true");
        std::wstring km;
        if (FindElement(x, L"keyMaterial", kb, ke, &km))
            pi.keyMaterial = Unescape(km);            // keep spaces of a pass phrase
        else
            pi.hasKey = false;
    }
    if (pi.ssid.empty()) pi.ssid = pi.name;
    return pi;
}

std::wstring AuthDisplay(const std::wstring& a)
{
    struct M { const wchar_t* k; const wchar_t* v; };
    static const M map[] = {
        { L"open", nullptr }, { L"shared", L"Shared (WEP)" },
        { L"WPA", L"WPA-Enterprise" }, { L"WPAPSK", L"WPA-Personal" },
        { L"WPA2", L"WPA2-Enterprise" }, { L"WPA2PSK", L"WPA2-Personal" },
        { L"WPA3", L"WPA3-Enterprise 192" }, { L"WPA3ENT192", L"WPA3-Enterprise 192" },
        { L"WPA3ENT", L"WPA3-Enterprise" }, { L"WPA3SAE", L"WPA3-Personal" },
        { L"OWE", L"OWE (Enhanced Open)" },
    };
    for (const M& m : map)
        if (EqualsNoCase(a, m.k)) return m.v ? m.v : L"";
    return a;
}

std::wstring EncDisplay(const std::wstring& e)
{
    if (EqualsNoCase(e, L"AES")) return L"AES (CCMP)";
    if (EqualsNoCase(e, L"none")) return L"-";
    return e;
}

std::wstring PrepareXmlForImport(const std::wstring& xml)
{
    std::wstring x = xml;
    // strip BOM / leading whitespace
    size_t s = 0;
    while (s < x.size() && (x[s] == 0xFEFF || iswspace(x[s]))) ++s;
    if (s) x.erase(0, s);
    if (x.compare(0, 5, L"<?xml") != 0) return x;
    size_t end = x.find(L"?>");
    if (end == npos) return x;
    size_t enc = x.find(L"encoding", 0);
    if (enc == npos || enc > end) return x;
    size_t q1 = x.find_first_of(L"\"'", enc);
    if (q1 == npos || q1 > end) return x;
    size_t q2 = x.find(x[q1], q1 + 1);
    if (q2 == npos || q2 > end) return x;
    size_t from = enc;
    while (from > 0 && iswspace(x[from - 1])) --from;
    x.erase(from, q2 + 1 - from);
    return x;
}

std::wstring MaskKeyMaterial(const std::wstring& xml, const std::wstring& mask)
{
    size_t b = 0, e = 0;
    if (!FindElement(xml, L"keyMaterial", 0, xml.size(), nullptr, &b, &e)) return xml;
    return xml.substr(0, b) + mask + xml.substr(e);
}

std::wstring ToCrLf(const std::wstring& s)
{
    std::wstring r;
    r.reserve(s.size() + s.size() / 20);
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == L'\n' && (i == 0 || s[i - 1] != L'\r')) r += L'\r';
        r += s[i];
    }
    return r;
}
