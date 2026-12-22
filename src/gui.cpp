// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - main window
// Copyright (c) 2026 Markus Debus
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <uxtheme.h>
#include <algorithm>
#include <set>
#include "gui.h"
#include "lang.h"
#include "ops.h"
#include "resource.h"
#include "util.h"

namespace {

const wchar_t* kMainClass = L"WLANTool.Main";
const wchar_t* kPageClass = L"WLANTool.Page";
const wchar_t* kXmlClass  = L"WLANTool.XmlView";
const wchar_t* kProjectUrl = L"https://github.com/fixsomebits/WLANTool";
const wchar_t* kWebsiteUrl = L"https://www.fixsomebits.net";
const wchar_t* kMailAddr   = L"info@fixsomebits.net";
const wchar_t* kDefaultDir = L"C:\\WLAN-Backup";
const wchar_t* kBullets = L"\x2022\x2022\x2022\x2022\x2022\x2022\x2022\x2022";

struct State {
    HINSTANCE inst = nullptr;
    HWND main = nullptr, tab = nullptr, pageEx = nullptr, pageIm = nullptr, log = nullptr, status = nullptr;
    HFONT font = nullptr, mono = nullptr;
    HBRUSH pageBrush = nullptr;
    COLORREF pageColor = 0;
    UINT dpi = 96;
    HICON iconBig = nullptr, iconSmall = nullptr;

    WlanClient wlan;
    bool wlanOk = false;
    bool elevated = false;
    std::vector<WlanInterface> ifs;
    std::vector<InstalledProfile> profiles;
    std::vector<ImportEntry> imports;
    std::set<std::wstring> exUnchecked;   // keys of unchecked profiles
    std::set<std::wstring> imUnchecked;   // lower-case paths of unchecked files

    bool populating = false;
    int sortCol[2] = { -1, -1 };
    bool sortAsc[2] = { true, true };
} g;

// ---------------------------------------------------------------- small helpers

int S(int v) { return MulDiv(v, (int)g.dpi, 96); }

HWND Ctl(int id)
{
    HWND h = GetDlgItem(g.pageEx, id);
    if (!h) h = GetDlgItem(g.pageIm, id);
    if (!h) h = GetDlgItem(g.main, id);
    return h;
}

bool Checked(int id) { return SendMessageW(Ctl(id), BM_GETCHECK, 0, 0) == BST_CHECKED; }
void SetCheck(int id, bool v) { SendMessageW(Ctl(id), BM_SETCHECK, v ? BST_CHECKED : BST_UNCHECKED, 0); }

std::wstring GetText(HWND h)
{
    int n = GetWindowTextLengthW(h);
    std::wstring s((size_t)n + 1, L'\0');
    GetWindowTextW(h, &s[0], n + 1);
    s.resize((size_t)n);
    return s;
}

UINT DpiOf(HWND h)
{
    typedef UINT(WINAPI * Fn)(HWND);
    static Fn fn = reinterpret_cast<Fn>(reinterpret_cast<void*>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow")));
    if (fn && h) return fn(h);
    HDC dc = GetDC(nullptr);
    UINT d = (UINT)GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(nullptr, dc);
    return d ? d : 96;
}

void CreateFonts()
{
    if (g.font) DeleteObject(g.font);
    if (g.mono) DeleteObject(g.mono);
    g.font = CreateFontW(-MulDiv(9, (int)g.dpi, 72), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                         CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g.mono = CreateFontW(-MulDiv(10, (int)g.dpi, 72), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                         CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
}

BOOL CALLBACK SetFontProc(HWND h, LPARAM font)
{
    SendMessageW(h, WM_SETFONT, (WPARAM)font, TRUE);
    return TRUE;
}

void ApplyFont() { EnumChildWindows(g.main, SetFontProc, (LPARAM)g.font); }

HWND MakeCtl(HWND parent, const wchar_t* cls, const wchar_t* text, DWORD style, int id, DWORD ex = 0)
{
    HWND h = CreateWindowExW(ex, cls, text, WS_CHILD | WS_VISIBLE | style, 0, 0, 10, 10, parent,
                             (HMENU)(INT_PTR)id, g.inst, nullptr);
    SendMessageW(h, WM_SETFONT, (WPARAM)g.font, FALSE);
    return h;
}

void Log(const std::wstring& s)
{
    if (!g.log) return;
    std::wstring line = TimeStampLog() + L"  " + s + L"\r\n";
    int len = GetWindowTextLengthW(g.log);
    SendMessageW(g.log, EM_SETSEL, (WPARAM)len, (LPARAM)len);
    SendMessageW(g.log, EM_REPLACESEL, FALSE, (LPARAM)line.c_str());
    SendMessageW(g.log, EM_SCROLLCARET, 0, 0);
}

void Msg(const std::wstring& text, UINT icon = MB_ICONINFORMATION)
{
    MessageBoxW(g.main, text.c_str(), L"WLANTool", MB_OK | icon);
}

// width of a single-line text in pixels (an '&' marks a mnemonic and is not counted)
int TextWidth(HFONT font, const std::wstring& s, bool prefix = true)
{
    HDC dc = GetDC(g.main);
    HGDIOBJ old = SelectObject(dc, font ? font : g.font);
    RECT r{ 0, 0, 0, 0 };
    DrawTextW(dc, s.c_str(), -1, &r, DT_CALCRECT | DT_SINGLELINE | (prefix ? 0 : DT_NOPREFIX));
    SelectObject(dc, old);
    ReleaseDC(g.main, dc);
    return r.right - r.left;
}

// height of a word-wrapped text with the given width
int TextHeight(HFONT font, const std::wstring& s, int width)
{
    HDC dc = GetDC(g.main);
    HGDIOBJ old = SelectObject(dc, font ? font : g.font);
    RECT r{ 0, 0, width, 0 };
    DrawTextW(dc, s.c_str(), -1, &r, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
    SelectObject(dc, old);
    ReleaseDC(g.main, dc);
    return r.bottom - r.top;
}

int LineHeight(HFONT font)
{
    HDC dc = GetDC(g.main);
    HGDIOBJ old = SelectObject(dc, font ? font : g.font);
    TEXTMETRICW tm{};
    GetTextMetricsW(dc, &tm);
    SelectObject(dc, old);
    ReleaseDC(g.main, dc);
    return tm.tmHeight;
}

// widths of controls from their (translated) texts, never below the given minimum
int CtlText(HWND page, int id, int pad, int minW)
{
    return std::max(minW, TextWidth(g.font, GetText(GetDlgItem(page, id))) + pad);
}
int BtnW(HWND page, int id, int minW) { return CtlText(page, id, S(24), minW); }
int ChkW(HWND page, int id, int minW) { return CtlText(page, id, S(26), minW); }
int LblW(HWND page, int id, int minW) { return CtlText(page, id, S(8), minW); }

// ---------------------------------------------------------------- list view helpers

void AddColumn(HWND lv, int idx, const wchar_t* text, int width)
{
    LVCOLUMNW c{};
    c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    c.pszText = const_cast<LPWSTR>(text);
    c.cx = S(width);
    c.iSubItem = idx;
    ListView_InsertColumn(lv, idx, &c);
}

int AddRow(HWND lv, LPARAM param, const std::wstring& first)
{
    LVITEMW it{};
    it.mask = LVIF_TEXT | LVIF_PARAM;
    it.iItem = ListView_GetItemCount(lv);
    it.pszText = const_cast<LPWSTR>(first.c_str());
    it.lParam = param;
    return ListView_InsertItem(lv, &it);
}

void SetSub(HWND lv, int item, int sub, const std::wstring& text)
{
    ListView_SetItemText(lv, item, sub, const_cast<LPWSTR>(text.c_str()));
}

LPARAM ItemParam(HWND lv, int i)
{
    LVITEMW it{};
    it.mask = LVIF_PARAM;
    it.iItem = i;
    ListView_GetItem(lv, &it);
    return it.lParam;
}

std::vector<size_t> CheckedParams(HWND lv)
{
    std::vector<size_t> r;
    int n = ListView_GetItemCount(lv);
    for (int i = 0; i < n; ++i)
        if (ListView_GetCheckState(lv, i)) r.push_back((size_t)ItemParam(lv, i));
    return r;
}

int CountChecked(HWND lv)
{
    int c = 0, n = ListView_GetItemCount(lv);
    for (int i = 0; i < n; ++i)
        if (ListView_GetCheckState(lv, i)) ++c;
    return c;
}

void SetupList(HWND lv)
{
    ListView_SetExtendedListViewStyle(lv, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER |
                                          LVS_EX_LABELTIP | LVS_EX_INFOTIP);
    SetWindowTheme(lv, L"Explorer", nullptr);
}

struct SortCtx { HWND lv; int col; bool asc; };

int CALLBACK SortProc(LPARAM a, LPARAM b, LPARAM ctx)
{
    const SortCtx* c = reinterpret_cast<const SortCtx*>(ctx);
    wchar_t ta[512], tb[512];
    ListView_GetItemText(c->lv, (int)a, c->col, ta, ARRAYSIZE(ta));
    ListView_GetItemText(c->lv, (int)b, c->col, tb, ARRAYSIZE(tb));
    int r = CompareStringEx(LOCALE_NAME_USER_DEFAULT, NORM_IGNORECASE | SORT_DIGITSASNUMBERS,
                            ta, -1, tb, -1, nullptr, nullptr, 0) - 2;
    return c->asc ? r : -r;
}

void SortList(int which)
{
    HWND lv = Ctl(which == 0 ? IDC_EX_LIST : IDC_IM_LIST);
    int col = g.sortCol[which];
    HWND hdr = ListView_GetHeader(lv);
    int n = Header_GetItemCount(hdr);
    for (int i = 0; i < n; ++i) {
        HDITEMW hi{};
        hi.mask = HDI_FORMAT;
        Header_GetItem(hdr, i, &hi);
        hi.fmt &= ~(HDF_SORTUP | HDF_SORTDOWN);
        if (i == col) hi.fmt |= g.sortAsc[which] ? HDF_SORTUP : HDF_SORTDOWN;
        Header_SetItem(hdr, i, &hi);
    }
    if (col < 0) return;
    SortCtx c{ lv, col, g.sortAsc[which] };
    ListView_SortItemsEx(lv, SortProc, (LPARAM)&c);
}

// ---------------------------------------------------------------- status

void UpdateStatus()
{
    if (!g.status) return;
    SendMessageW(g.status, SB_SETTEXTW, 0, (LPARAM)T(g.elevated ? S_STATUS_ADMIN : S_STATUS_NOADMIN));
    std::wstring right;
    if (TabCtrl_GetCurSel(g.tab) == 1) {
        HWND lv = Ctl(IDC_IM_LIST);
        right = Fmt(T(S_STATUS_FILES), ListView_GetItemCount(lv), CountChecked(lv));
    } else {
        HWND lv = Ctl(IDC_EX_LIST);
        right = Fmt(T(S_STATUS_PROFILES), ListView_GetItemCount(lv), CountChecked(lv));
    }
    SendMessageW(g.status, SB_SETTEXTW, 1, (LPARAM)right.c_str());
}

// ---------------------------------------------------------------- export list

std::wstring ExKey(const InstalledProfile& p)
{
    std::wstring itf = p.ifIndex < g.ifs.size() ? g.ifs[p.ifIndex].description : std::wstring();
    return ToLower(itf + L"|" + p.name);
}

bool ShowKeys() { return Checked(IDC_EX_SHOWKEYS); }

void FillExportList()
{
    HWND lv = Ctl(IDC_EX_LIST);
    int sel = ComboBox_GetCurSel(Ctl(IDC_EX_ADAPTER));
    bool show = ShowKeys();
    g.populating = true;
    SendMessageW(lv, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(lv);
    for (size_t i = 0; i < g.profiles.size(); ++i) {
        const InstalledProfile& p = g.profiles[i];
        if (sel > 0 && p.ifIndex != (size_t)(sel - 1)) continue;
        int row = AddRow(lv, (LPARAM)i, p.name);
        SetSub(lv, row, 1, p.info.ssid);
        SetSub(lv, row, 2, AuthText(p.info));
        SetSub(lv, row, 3, EncDisplay(p.info.encryption));
        SetSub(lv, row, 4, p.xml.empty() ? std::wstring(L"?") : KeyText(p.info, show));
        SetSub(lv, row, 5, ModeText(p.info));
        SetSub(lv, row, 6, ScopeText(p.flags));
        SetSub(lv, row, 7, g.ifs[p.ifIndex].Display());
        ListView_SetCheckState(lv, row, g.exUnchecked.count(ExKey(p)) == 0);
    }
    SortList(0);
    SendMessageW(lv, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(lv, nullptr, TRUE);
    g.populating = false;
    UpdateStatus();
}

// ---------------------------------------------------------------- import list

void UpdateImportStatuses()
{
    for (auto& e : g.imports) {
        if (!e.info.valid || e.resultSet) continue;
        e.status = ProfileExistsAnywhere(g.profiles, e.info.name) ? T(S_ST_EXISTS) : T(S_ST_NEW);
    }
}

void FillImportList()
{
    HWND lv = Ctl(IDC_IM_LIST);
    bool show = ShowKeys();
    g.populating = true;
    SendMessageW(lv, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(lv);
    for (size_t i = 0; i < g.imports.size(); ++i) {
        const ImportEntry& e = g.imports[i];
        int row = AddRow(lv, (LPARAM)i, FileNameOf(e.path));
        if (e.info.valid) {
            SetSub(lv, row, 1, e.info.name);
            SetSub(lv, row, 2, e.info.ssid);
            SetSub(lv, row, 3, AuthText(e.info));
            SetSub(lv, row, 4, KeyText(e.info, show));
        }
        SetSub(lv, row, 5, e.status);
        ListView_SetCheckState(lv, row, e.info.valid && g.imUnchecked.count(ToLower(e.path)) == 0);
    }
    SortList(1);
    SendMessageW(lv, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(lv, nullptr, TRUE);
    g.populating = false;
    UpdateStatus();
}

void AddImportFiles(const std::vector<std::wstring>& files, bool replaceAll, const std::wstring& sourceText)
{
    if (replaceAll) g.imports.clear();
    int added = 0;
    for (const auto& f : files) {
        ImportEntry e;
        bool ok = LoadImportFile(f, e);
        if (!ok) Log(Fmt(T(S_LOG_INVALID_FILE), f.c_str()));
        else if (e.info.hasKey && e.info.keyProtected) Log(Fmt(T(S_LOG_ENCRYPTED_HINT), FileNameOf(f).c_str()));
        bool replaced = false;
        for (auto& old : g.imports)
            if (EqualsNoCase(old.path, f)) { old = e; replaced = true; break; }
        if (!replaced) g.imports.push_back(e);
        ++added;
    }
    UpdateImportStatuses();
    FillImportList();
    Log(Fmt(T(S_LOG_LOADED), added, sourceText.c_str()));
}

void LoadImportFolder(const std::wstring& dir)
{
    AddImportFiles(ListXmlFiles(dir), true, dir);
}

// ---------------------------------------------------------------- adapters / profiles

void FillCombo(HWND cb)
{
    int old = ComboBox_GetCurSel(cb);
    ComboBox_ResetContent(cb);
    ComboBox_AddString(cb, T(S_ADAPTER_ALL));
    for (const auto& i : g.ifs) ComboBox_AddString(cb, i.Display().c_str());
    ComboBox_SetCurSel(cb, (old >= 0 && old <= (int)g.ifs.size()) ? old : 0);
}

void ReloadProfiles(bool logSummary)
{
    HCURSOR oldCur = SetCursor(LoadCursor(nullptr, IDC_WAIT));
    if (!g.wlanOk) {
        DWORD r = g.wlan.Open();
        if (r != ERROR_SUCCESS) {
            if (logSummary) Log(Fmt(T(S_MSG_WLANOPEN_FAIL), Win32ErrorText(r).c_str()));
            g.ifs.clear();
            g.profiles.clear();
        } else {
            g.wlanOk = true;
        }
    }
    if (g.wlanOk) {
        DWORD r = g.wlan.EnumInterfaces(g.ifs);
        if (r != ERROR_SUCCESS) Log(Fmt(T(S_MSG_WLANOPEN_FAIL), Win32ErrorText(r).c_str()));
        std::vector<std::wstring> errors;
        // always ask for the plain text key: without permission Windows returns it encrypted (no error)
        g.wlan.LoadAll(g.ifs, true, g.profiles, errors);
        for (const auto& e : errors) Log(e);
        if (logSummary) {
            if (g.ifs.empty()) Log(T(S_MSG_NOWLAN));
            else Log(Fmt(T(S_LOG_ADAPTERS), (int)g.ifs.size(), (int)g.profiles.size()));
        }
    }
    FillCombo(Ctl(IDC_EX_ADAPTER));
    FillCombo(Ctl(IDC_IM_TARGET));
    FillExportList();
    UpdateImportStatuses();
    FillImportList();
    SetCursor(oldCur);
}

// ---------------------------------------------------------------- dialogs

bool BrowseFolder(const wchar_t* title, std::wstring& path)
{
    IFileOpenDialog* dlg = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dlg))))
        return false;
    DWORD opts = 0;
    dlg->GetOptions(&opts);
    dlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
    dlg->SetTitle(title);
    std::wstring start = path;
    while (!start.empty() && !DirExists(start)) {             // nearest existing parent
        size_t p = start.find_last_of(L'\\');
        if (p == std::wstring::npos) { start.clear(); break; }
        start.resize(p);
    }
    if (!start.empty()) {
        IShellItem* si = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(start.c_str(), nullptr, IID_PPV_ARGS(&si)))) {
            dlg->SetFolder(si);
            si->Release();
        }
    }
    bool ok = false;
    if (SUCCEEDED(dlg->Show(g.main))) {
        IShellItem* res = nullptr;
        if (SUCCEEDED(dlg->GetResult(&res))) {
            PWSTR p = nullptr;
            if (SUCCEEDED(res->GetDisplayName(SIGDN_FILESYSPATH, &p)) && p) {
                path = p;
                CoTaskMemFree(p);
                ok = true;
            }
            res->Release();
        }
    }
    dlg->Release();
    return ok;
}

std::vector<std::wstring> BrowseFiles(const std::wstring& initialDir)
{
    std::vector<wchar_t> buf(1 << 16, L'\0');
    std::wstring filter = std::wstring(T(S_DLG_XML_FILTER)) + L'\0' + L"*.xml" + L'\0' +
                          T(S_DLG_ALL_FILTER) + L'\0' + L"*.*" + L'\0';
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g.main;
    ofn.lpstrFilter = filter.c_str();
    ofn.lpstrFile = buf.data();
    ofn.nMaxFile = (DWORD)buf.size();
    ofn.lpstrInitialDir = DirExists(initialDir) ? initialDir.c_str() : nullptr;
    ofn.Flags = OFN_ALLOWMULTISELECT | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
    std::vector<std::wstring> files;
    if (!GetOpenFileNameW(&ofn)) return files;
    const wchar_t* p = buf.data();
    std::wstring first = p;
    p += first.size() + 1;
    if (!*p) { files.push_back(first); return files; }
    while (*p) {
        files.push_back(JoinPath(first, p));
        p += wcslen(p) + 1;
    }
    return files;
}

// ---------------------------------------------------------------- XML viewer

LRESULT CALLBACK XmlProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_CREATE: {
        HWND e = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE |
                                 ES_READONLY | ES_AUTOHSCROLL | ES_AUTOVSCROLL | ES_NOHIDESEL,
                                 0, 0, 10, 10, h, (HMENU)1, g.inst, nullptr);
        SendMessageW(e, WM_SETFONT, (WPARAM)g.mono, FALSE);
        SendMessageW(e, EM_SETLIMITTEXT, 0, 0);
        UINT tabStop = 12;   // dialog units, about 3 characters
        SendMessageW(e, EM_SETTABSTOPS, 1, (LPARAM)&tabStop);
        const wchar_t* text = static_cast<const wchar_t*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        if (text) SetWindowTextW(e, text);
        return 0;
    }
    case WM_SIZE:
        MoveWindow(GetDlgItem(h, 1), 0, 0, LOWORD(l), HIWORD(l), TRUE);
        return 0;
    case WM_SETFOCUS:
        SetFocus(GetDlgItem(h, 1));
        return 0;
    case WM_CTLCOLORSTATIC:
        SetBkColor((HDC)w, GetSysColor(COLOR_WINDOW));
        SetTextColor((HDC)w, GetSysColor(COLOR_WINDOWTEXT));
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    case WM_DPICHANGED: {
        const RECT* r = reinterpret_cast<const RECT*>(l);
        SetWindowPos(h, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    }
    return DefWindowProcW(h, m, w, l);
}

void ShowXml(const std::wstring& title, const std::wstring& xml, const ProfileInfo& info)
{
    std::wstring text = xml;
    if (!ShowKeys() && info.hasKey && !info.keyProtected) text = MaskKeyMaterial(text, kBullets);
    text = ToCrLf(text);
    HWND w = CreateWindowExW(0, kXmlClass, Fmt(T(S_XML_TITLE), title.c_str()).c_str(), WS_OVERLAPPEDWINDOW,
                             CW_USEDEFAULT, CW_USEDEFAULT, S(780), S(560), g.main, nullptr, g.inst,
                             const_cast<wchar_t*>(text.c_str()));
    if (!w) return;
    SendMessageW(w, WM_SETICON, ICON_BIG, (LPARAM)g.iconBig);
    SendMessageW(w, WM_SETICON, ICON_SMALL, (LPARAM)g.iconSmall);
    ShowWindow(w, SW_SHOW);
}

bool IsXmlViewer(HWND h)
{
    wchar_t cls[64] = {};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    return wcscmp(cls, kXmlClass) == 0;
}

// ---------------------------------------------------------------- actions

void LogFnAdapter(const std::wstring& s) { Log(s); }

void SaveSettings();

void OnExport()
{
    HWND lv = Ctl(IDC_EX_LIST);
    std::vector<const InstalledProfile*> sel;
    for (size_t i : CheckedParams(lv))
        if (i < g.profiles.size()) sel.push_back(&g.profiles[i]);
    if (sel.empty()) { Msg(T(S_MSG_NOTHING_CHECKED), MB_ICONWARNING); return; }

    ExportOptions opt;
    opt.dir = Trim(GetText(Ctl(IDC_EX_DIR)));
    if (opt.dir.empty()) { Msg(T(S_MSG_NODIR), MB_ICONWARNING); SetFocus(Ctl(IDC_EX_DIR)); return; }
    opt.clear = Checked(IDC_EX_CLEAR);
    opt.plainNames = Checked(IDC_EX_NAMES_PLAIN);
    opt.subfolder = Checked(IDC_EX_SUBFOLDER);
    opt.csv = Checked(IDC_EX_CSV);

    if (opt.clear && !g.elevated) {
        if (MessageBoxW(g.main, T(S_MSG_CLEAR_NOADMIN), L"WLANTool", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES)
            return;
        Log(T(S_LOG_NOT_ELEVATED_KEYS));
    }

    HCURSOR oldCur = SetCursor(LoadCursor(nullptr, IDC_WAIT));
    ExportResult res = ExportProfiles(g.wlan, g.ifs, sel, opt, LogFnAdapter);
    SetCursor(oldCur);
    if (res.fatal != ERROR_SUCCESS) {
        Msg(Fmt(T(S_MSG_CREATEDIR_FAIL), res.targetDir.c_str(), Win32ErrorText(res.fatal).c_str()), MB_ICONERROR);
        return;
    }
    Log(Fmt(T(S_LOG_EXPORT_DONE), res.ok, (int)sel.size(), res.targetDir.c_str()));
    if (Checked(IDC_EX_OPENFOLDER) && res.ok > 0)
        ShellExecuteW(g.main, L"open", res.targetDir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    SaveSettings();
}

void OnDelete()
{
    HWND lv = Ctl(IDC_EX_LIST);
    std::vector<size_t> sel = CheckedParams(lv);
    if (sel.empty()) { Msg(T(S_MSG_NOTHING_CHECKED), MB_ICONWARNING); return; }
    std::wstring names;
    for (size_t k = 0; k < sel.size(); ++k) {
        if (k == 12) { names += L"..."; break; }
        const InstalledProfile& p = g.profiles[sel[k]];
        names += L"\x2022 " + p.name + L"  (" + g.ifs[p.ifIndex].ShortName() + L")\n";
    }
    std::wstring q = Fmt(T(S_MSG_CONFIRM_DELETE), (int)sel.size(), names.c_str());
    if (MessageBoxW(g.main, q.c_str(), L"WLANTool", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES) return;
    for (size_t i : sel) {
        const InstalledProfile& p = g.profiles[i];
        const WlanInterface& itf = g.ifs[p.ifIndex];
        DWORD r = g.wlan.DeleteProfile(itf.guid, p.name);
        if (r == ERROR_SUCCESS) Log(Fmt(T(S_LOG_DELETED), p.name.c_str(), itf.ShortName().c_str()));
        else Log(Fmt(T(S_LOG_DELETE_ERR), p.name.c_str(), itf.ShortName().c_str(), Win32ErrorText(r).c_str()));
    }
    ReloadProfiles(false);
}

void OnImport()
{
    if (g.ifs.empty()) { Msg(T(S_MSG_NOINTERFACE_IMPORT), MB_ICONWARNING); return; }
    HWND lv = Ctl(IDC_IM_LIST);
    std::vector<size_t> sel;
    for (size_t i : CheckedParams(lv))
        if (i < g.imports.size() && g.imports[i].info.valid) sel.push_back(i);
    if (sel.empty()) { Msg(T(S_MSG_NOTHING_CHECKED), MB_ICONWARNING); return; }

    std::vector<size_t> targets;
    int t = ComboBox_GetCurSel(Ctl(IDC_IM_TARGET));
    if (t > 0 && (size_t)t <= g.ifs.size()) targets.push_back((size_t)(t - 1));
    else for (size_t i = 0; i < g.ifs.size(); ++i) targets.push_back(i);

    ImportOptions opt;
    opt.perUser = Checked(IDC_IM_SCOPE_USER);
    opt.overwrite = Checked(IDC_IM_OVERWRITE);

    HCURSOR oldCur = SetCursor(LoadCursor(nullptr, IDC_WAIT));
    int done = 0, skipped = 0, failed = 0;
    for (size_t i : sel) {
        ImportEntry& e = g.imports[i];
        ImportResult r = ImportEntryTo(g.wlan, g.ifs, targets, g.profiles, e, opt, LogFnAdapter);
        e.status = r.status;
        e.resultSet = true;
        done += r.done;
        skipped += r.skipped;
        failed += r.failed;
    }
    SetCursor(oldCur);
    Log(Fmt(T(S_LOG_IMPORT_DONE), done, skipped, failed));
    ReloadProfiles(false);
    SaveSettings();
}

void OnDropFiles(HDROP drop)
{
    UINT n = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
    std::vector<std::wstring> files;
    std::vector<std::wstring> dirs;
    for (UINT i = 0; i < n; ++i) {
        UINT len = DragQueryFileW(drop, i, nullptr, 0);
        std::wstring p((size_t)len + 1, L'\0');
        DragQueryFileW(drop, i, &p[0], len + 1);
        p.resize(len);
        if (DirExists(p)) dirs.push_back(p);
        else files.push_back(p);
    }
    DragFinish(drop);
    TabCtrl_SetCurSel(g.tab, 1);
    ShowWindow(g.pageEx, SW_HIDE);
    ShowWindow(g.pageIm, SW_SHOW);
    if (dirs.size() == 1 && files.empty()) {
        SetWindowTextW(Ctl(IDC_IM_SRC), dirs[0].c_str());
        LoadImportFolder(dirs[0]);
        return;
    }
    for (const auto& d : dirs) {
        auto x = ListXmlFiles(d);
        files.insert(files.end(), x.begin(), x.end());
    }
    if (!files.empty())
        AddImportFiles(files, false, files.size() == 1 ? files[0] : FileNameOf(files[0]) + L", ...");
}

// ---------------------------------------------------------------- context menu

void ShowContextMenu(HWND lv, LPARAM lp)
{
    bool isImport = GetDlgCtrlID(lv) == IDC_IM_LIST;
    int item = -1;
    POINT pt{};
    if (lp == -1) {
        item = ListView_GetNextItem(lv, -1, LVNI_FOCUSED);
        RECT r{};
        if (item >= 0 && ListView_GetItemRect(lv, item, &r, LVIR_LABEL)) pt = { r.left, r.bottom };
        ClientToScreen(lv, &pt);
    } else {
        pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        LVHITTESTINFO ht{};
        ht.pt = pt;
        ScreenToClient(lv, &ht.pt);
        item = ListView_HitTest(lv, &ht);
    }
    if (item < 0) return;
    ListView_SetItemState(lv, -1, 0, LVIS_SELECTED);
    ListView_SetItemState(lv, item, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);

    size_t idx = (size_t)ItemParam(lv, item);
    const ProfileInfo* info = nullptr;
    const std::wstring* xml = nullptr;
    std::wstring title;
    if (isImport) {
        if (idx >= g.imports.size()) return;
        info = &g.imports[idx].info;
        xml = &g.imports[idx].xml;
        title = FileNameOf(g.imports[idx].path);
    } else {
        if (idx >= g.profiles.size()) return;
        info = &g.profiles[idx].info;
        xml = &g.profiles[idx].xml;
        title = g.profiles[idx].name;
    }

    HMENU m = CreatePopupMenu();
    bool keyOk = info->valid && info->hasKey && !info->keyProtected && !info->keyMaterial.empty();
    AppendMenuW(m, MF_STRING | (keyOk ? 0 : MF_GRAYED), IDM_CTX_COPYKEY, T(S_CTX_COPYKEY));
    AppendMenuW(m, MF_STRING | (info->valid ? 0 : MF_GRAYED), IDM_CTX_COPYSSID, T(S_CTX_COPYSSID));
    AppendMenuW(m, MF_STRING | (xml->empty() ? MF_GRAYED : 0), IDM_CTX_SHOWXML, T(S_CTX_SHOWXML));
    if (isImport) {
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING, IDM_CTX_REMOVE, T(S_CTX_REMOVE));
    }
    SetMenuDefaultItem(m, IDM_CTX_SHOWXML, FALSE);
    int cmd = (int)TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, g.main, nullptr);
    DestroyMenu(m);

    switch (cmd) {
    case IDM_CTX_COPYKEY: CopyToClipboard(g.main, info->keyMaterial); break;
    case IDM_CTX_COPYSSID: CopyToClipboard(g.main, info->ssid); break;
    case IDM_CTX_SHOWXML: ShowXml(title, *xml, *info); break;
    case IDM_CTX_REMOVE:
        g.imports.erase(g.imports.begin() + (ptrdiff_t)idx);
        FillImportList();
        break;
    }
}

void ShowItemXml(HWND lv, int item)
{
    if (item < 0) return;
    size_t idx = (size_t)ItemParam(lv, item);
    if (GetDlgCtrlID(lv) == IDC_IM_LIST) {
        if (idx < g.imports.size() && !g.imports[idx].xml.empty())
            ShowXml(FileNameOf(g.imports[idx].path), g.imports[idx].xml, g.imports[idx].info);
    } else if (idx < g.profiles.size() && !g.profiles[idx].xml.empty()) {
        ShowXml(g.profiles[idx].name, g.profiles[idx].xml, g.profiles[idx].info);
    }
}

// ---------------------------------------------------------------- settings

void LoadSettings()
{
    SetWindowTextW(Ctl(IDC_EX_DIR), IniGet(L"ExportDir", kDefaultDir).c_str());
    SetWindowTextW(Ctl(IDC_IM_SRC), IniGet(L"ImportDir", kDefaultDir).c_str());
    SetCheck(IDC_EX_CLEAR, IniGetInt(L"ExportClear", 1) != 0);
    bool plain = IniGetInt(L"ExportPlainNames", 0) != 0;
    SetCheck(IDC_EX_NAMES_PLAIN, plain);
    SetCheck(IDC_EX_NAMES_NETSH, !plain);
    SetCheck(IDC_EX_SUBFOLDER, IniGetInt(L"ExportSubfolder", 0) != 0);
    SetCheck(IDC_EX_CSV, IniGetInt(L"ExportCsv", 0) != 0);
    SetCheck(IDC_EX_OPENFOLDER, IniGetInt(L"ExportOpenFolder", 1) != 0);
    SetCheck(IDC_EX_SHOWKEYS, IniGetInt(L"ShowPasswords", 0) != 0);
    bool user = IniGetInt(L"ImportCurrentUser", 0) != 0;
    SetCheck(IDC_IM_SCOPE_USER, user);
    SetCheck(IDC_IM_SCOPE_ALL, !user);
    SetCheck(IDC_IM_OVERWRITE, IniGetInt(L"ImportOverwrite", 1) != 0);
}

void SaveSettings()
{
    if (!g.main || !IsWindow(g.main)) return;
    IniSet(L"ExportDir", Trim(GetText(Ctl(IDC_EX_DIR))));
    IniSet(L"ImportDir", Trim(GetText(Ctl(IDC_IM_SRC))));
    IniSetInt(L"ExportClear", Checked(IDC_EX_CLEAR));
    IniSetInt(L"ExportPlainNames", Checked(IDC_EX_NAMES_PLAIN));
    IniSetInt(L"ExportSubfolder", Checked(IDC_EX_SUBFOLDER));
    IniSetInt(L"ExportCsv", Checked(IDC_EX_CSV));
    IniSetInt(L"ExportOpenFolder", Checked(IDC_EX_OPENFOLDER));
    IniSetInt(L"ShowPasswords", Checked(IDC_EX_SHOWKEYS));
    IniSetInt(L"ImportCurrentUser", Checked(IDC_IM_SCOPE_USER));
    IniSetInt(L"ImportOverwrite", Checked(IDC_IM_OVERWRITE));
    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    if (GetWindowPlacement(g.main, &wp)) {
        const RECT& r = wp.rcNormalPosition;
        IniSet(L"Window", Fmt(L"%d,%d,%d,%d,%d", (int)r.left, (int)r.top, (int)(r.right - r.left),
                              (int)(r.bottom - r.top), wp.showCmd == SW_SHOWMAXIMIZED ? 1 : 0));
    }
}

bool RestorePlacement(int& showCmd)
{
    int x = 0, y = 0, w = 0, h = 0, max = 0;
    std::wstring s = IniGet(L"Window", L"");
    if (swscanf(s.c_str(), L"%d,%d,%d,%d,%d", &x, &y, &w, &h, &max) != 5 || w < 200 || h < 200) return false;
    RECT r{ x, y, x + w, y + h };
    if (!MonitorFromRect(&r, MONITOR_DEFAULTTONULL)) return false;
    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    wp.showCmd = SW_HIDE;
    wp.rcNormalPosition = r;
    SetWindowPlacement(g.main, &wp);
    if (max) showCmd = SW_SHOWMAXIMIZED;
    return true;
}

void SetLanguage(const wchar_t* lang)
{
    IniSet(L"Language", lang);
    Msg(T(S_MSG_LANG_RESTART));
    SaveSettings();
    // an instance without administrator rights stays without them (no new prompt)
    if (RestartSelf(false, g.elevated ? L"" : L"/noelevate")) DestroyWindow(g.main);
}

// ---------------------------------------------------------------- creation / layout

void CreateMenus()
{
    HMENU bar = CreateMenu();
    HMENU file = CreatePopupMenu();
    AppendMenuW(file, MF_STRING, IDM_REFRESH, T(S_MENU_REFRESH));
    AppendMenuW(file, MF_STRING, IDM_CLEARLOG, T(S_CTX_CLEARLOG));
    AppendMenuW(file, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(file, MF_STRING, IDM_EXIT, T(S_MENU_EXIT));
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)file, T(S_MENU_FILE));

    HMENU lang = CreatePopupMenu();
    std::wstring cur = ToLower(IniGet(L"Language", L"auto"));
    AppendMenuW(lang, MF_STRING, IDM_LANG_AUTO, T(S_MENU_LANG_AUTO));
    AppendMenuW(lang, MF_SEPARATOR, 0, nullptr);
    int langCount = 0;
    const LangInfo* langs = LangList(&langCount);
    int checkedId = IDM_LANG_AUTO;
    for (int i = 0; i < langCount && IDM_LANG_FIRST + i <= IDM_LANG_LAST; ++i) {
        AppendMenuW(lang, MF_STRING, IDM_LANG_FIRST + i, langs[i].name);
        if (cur == langs[i].code) checkedId = IDM_LANG_FIRST + i;
    }
    CheckMenuRadioItem(lang, IDM_LANG_AUTO, IDM_LANG_LAST, checkedId, MF_BYCOMMAND);
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)lang, T(S_MENU_LANG));

    HMENU help = CreatePopupMenu();
    AppendMenuW(help, MF_STRING, IDM_CMDLINE, T(S_MENU_CMDLINE));
    AppendMenuW(help, MF_STRING, IDM_PROJECT, T(S_MENU_PROJECT));
    AppendMenuW(help, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(help, MF_STRING, IDM_ABOUT, T(S_MENU_ABOUT));
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)help, T(S_MENU_HELP));
    SetMenu(g.main, bar);
}

void CreateExportPage()
{
    HWND p = g.pageEx;
    MakeCtl(p, L"STATIC", T(S_LBL_ADAPTER), SS_LEFT | SS_NOPREFIX, IDC_EX_ADAPTER_LBL);
    MakeCtl(p, WC_COMBOBOXW, L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, IDC_EX_ADAPTER);
    MakeCtl(p, L"BUTTON", T(S_BTN_REFRESH), BS_PUSHBUTTON | WS_TABSTOP, IDC_EX_REFRESH);
    MakeCtl(p, L"BUTTON", T(S_CHK_SHOWKEYS), BS_AUTOCHECKBOX | WS_TABSTOP, IDC_EX_SHOWKEYS);

    HWND lv = MakeCtl(p, WC_LISTVIEWW, L"", LVS_REPORT | LVS_SHOWSELALWAYS | WS_TABSTOP, IDC_EX_LIST, WS_EX_CLIENTEDGE);
    SetupList(lv);
    AddColumn(lv, 0, T(S_COL_PROFILE), 160);
    AddColumn(lv, 1, T(S_COL_SSID), 145);
    AddColumn(lv, 2, T(S_COL_AUTH), 115);
    AddColumn(lv, 3, T(S_COL_ENC), 108);
    AddColumn(lv, 4, T(S_COL_KEY), 150);
    AddColumn(lv, 5, T(S_COL_MODE), 85);
    AddColumn(lv, 6, T(S_COL_SCOPE), 100);
    AddColumn(lv, 7, T(S_COL_ADAPTER), 230);

    MakeCtl(p, L"BUTTON", T(S_BTN_SELALL), BS_PUSHBUTTON | WS_TABSTOP, IDC_EX_SELALL);
    MakeCtl(p, L"BUTTON", T(S_BTN_SELNONE), BS_PUSHBUTTON | WS_TABSTOP, IDC_EX_SELNONE);
    MakeCtl(p, L"BUTTON", T(S_BTN_DELETE), BS_PUSHBUTTON | WS_TABSTOP, IDC_EX_DELETE);

    MakeCtl(p, L"BUTTON", T(S_GRP_EXPORT), BS_GROUPBOX, IDC_EX_GROUP);
    MakeCtl(p, L"BUTTON", T(S_CHK_CLEAR), BS_AUTOCHECKBOX | WS_TABSTOP, IDC_EX_CLEAR);
    MakeCtl(p, L"BUTTON", T(S_CHK_SUBFOLDER), BS_AUTOCHECKBOX | WS_TABSTOP, IDC_EX_SUBFOLDER);
    MakeCtl(p, L"STATIC", T(S_LBL_NAMES), SS_LEFT | SS_NOPREFIX, IDC_EX_NAMES_LBL);
    MakeCtl(p, L"BUTTON", T(S_RAD_NETSH), BS_AUTORADIOBUTTON | WS_GROUP | WS_TABSTOP, IDC_EX_NAMES_NETSH);
    MakeCtl(p, L"BUTTON", T(S_RAD_PLAIN), BS_AUTORADIOBUTTON, IDC_EX_NAMES_PLAIN);
    MakeCtl(p, L"BUTTON", T(S_CHK_CSV), BS_AUTOCHECKBOX | WS_GROUP | WS_TABSTOP, IDC_EX_CSV);
    MakeCtl(p, L"BUTTON", T(S_CHK_OPENFOLDER), BS_AUTOCHECKBOX | WS_TABSTOP, IDC_EX_OPENFOLDER);

    MakeCtl(p, L"STATIC", T(S_LBL_TARGETDIR), SS_LEFT | SS_NOPREFIX, IDC_EX_DIR_LBL);
    HWND ed = MakeCtl(p, L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP, IDC_EX_DIR, WS_EX_CLIENTEDGE);
    SHAutoComplete(ed, SHACF_FILESYS_DIRS);
    MakeCtl(p, L"BUTTON", L"...", BS_PUSHBUTTON | WS_TABSTOP, IDC_EX_BROWSE);
    MakeCtl(p, L"BUTTON", T(S_BTN_EXPORT), BS_PUSHBUTTON | WS_TABSTOP, IDC_EX_EXPORT);
}

void CreateImportPage()
{
    HWND p = g.pageIm;
    MakeCtl(p, L"STATIC", T(S_LBL_SOURCE), SS_LEFT | SS_NOPREFIX, IDC_IM_SRC_LBL);
    HWND ed = MakeCtl(p, L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP, IDC_IM_SRC, WS_EX_CLIENTEDGE);
    SHAutoComplete(ed, SHACF_FILESYSTEM);
    MakeCtl(p, L"BUTTON", T(S_BTN_FOLDER), BS_PUSHBUTTON | WS_TABSTOP, IDC_IM_FOLDER);
    MakeCtl(p, L"BUTTON", T(S_BTN_FILES), BS_PUSHBUTTON | WS_TABSTOP, IDC_IM_FILES);
    MakeCtl(p, L"BUTTON", T(S_BTN_RELOAD), BS_PUSHBUTTON | WS_TABSTOP, IDC_IM_RELOAD);

    HWND lv = MakeCtl(p, WC_LISTVIEWW, L"", LVS_REPORT | LVS_SHOWSELALWAYS | WS_TABSTOP, IDC_IM_LIST, WS_EX_CLIENTEDGE);
    SetupList(lv);
    AddColumn(lv, 0, T(S_COL_FILE), 220);
    AddColumn(lv, 1, T(S_COL_PROFILE), 160);
    AddColumn(lv, 2, T(S_COL_SSID), 150);
    AddColumn(lv, 3, T(S_COL_AUTH), 115);
    AddColumn(lv, 4, T(S_COL_KEY), 140);
    AddColumn(lv, 5, T(S_COL_STATUS), 260);

    MakeCtl(p, L"BUTTON", T(S_BTN_SELALL), BS_PUSHBUTTON | WS_TABSTOP, IDC_IM_SELALL);
    MakeCtl(p, L"BUTTON", T(S_BTN_SELNONE), BS_PUSHBUTTON | WS_TABSTOP, IDC_IM_SELNONE);
    MakeCtl(p, L"BUTTON", T(S_BTN_CLEARLIST), BS_PUSHBUTTON | WS_TABSTOP, IDC_IM_CLEARLIST);

    MakeCtl(p, L"BUTTON", T(S_GRP_IMPORT), BS_GROUPBOX, IDC_IM_GROUP);
    MakeCtl(p, L"STATIC", T(S_LBL_SCOPE), SS_LEFT | SS_NOPREFIX, IDC_IM_SCOPE_LBL);
    MakeCtl(p, L"BUTTON", T(S_RAD_ALLUSERS), BS_AUTORADIOBUTTON | WS_GROUP | WS_TABSTOP, IDC_IM_SCOPE_ALL);
    MakeCtl(p, L"BUTTON", T(S_RAD_CURUSER), BS_AUTORADIOBUTTON, IDC_IM_SCOPE_USER);
    MakeCtl(p, L"STATIC", T(S_LBL_TARGETIF), SS_LEFT | SS_NOPREFIX | WS_GROUP, IDC_IM_TARGET_LBL);
    MakeCtl(p, WC_COMBOBOXW, L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, IDC_IM_TARGET);
    MakeCtl(p, L"BUTTON", T(S_CHK_OVERWRITE), BS_AUTOCHECKBOX | WS_TABSTOP, IDC_IM_OVERWRITE);
    MakeCtl(p, L"BUTTON", T(S_BTN_IMPORT), BS_PUSHBUTTON | WS_TABSTOP, IDC_IM_IMPORT);
}

void Mv(HWND page, int id, int x, int y, int w, int h)
{
    MoveWindow(GetDlgItem(page, id), x, y, std::max(w, 0), std::max(h, 0), FALSE);
}

void LayoutExportPage(int W, int H)
{
    HWND p = g.pageEx;
    int m = S(10), rowH = S(25), gap = S(8);
    int lblW = std::max(LblW(p, IDC_EX_ADAPTER_LBL, S(100)), LblW(p, IDC_EX_DIR_LBL, S(100)));
    int y = m;
    Mv(p, IDC_EX_ADAPTER_LBL, m, y + S(4), lblW, S(18));
    int chkW = ChkW(p, IDC_EX_SHOWKEYS, S(190)), refW = BtnW(p, IDC_EX_REFRESH, S(125));
    int comboW = std::max(S(150), std::min(S(420), W - 2 * m - lblW - refW - gap - chkW - S(16)));
    Mv(p, IDC_EX_ADAPTER, m + lblW, y + S(1), comboW, S(300));
    Mv(p, IDC_EX_REFRESH, m + lblW + comboW + gap, y, refW, rowH);
    Mv(p, IDC_EX_SHOWKEYS, W - m - chkW, y + S(3), chkW, S(20));
    y += rowH + gap;

    int yDir = H - m - rowH;
    int gH = S(106);
    int gY = yDir - gap - gH;
    int yBtn = gY - gap - rowH;
    Mv(p, IDC_EX_LIST, m, y, W - 2 * m, std::max(S(60), yBtn - gap - y));
    int bw = std::max(BtnW(p, IDC_EX_SELALL, S(135)), BtnW(p, IDC_EX_SELNONE, S(135)));
    int delW = BtnW(p, IDC_EX_DELETE, S(170));
    Mv(p, IDC_EX_SELALL, m, yBtn, bw, rowH);
    Mv(p, IDC_EX_SELNONE, m + bw + gap, yBtn, bw, rowH);
    Mv(p, IDC_EX_DELETE, W - m - delW, yBtn, delW, rowH);

    Mv(p, IDC_EX_GROUP, m, gY, W - 2 * m, gH);
    int half = (W - 2 * m) / 2;
    int cx1 = m + S(12), cx2 = m + half + S(8);
    int colW = half - S(24);
    int r1 = gY + S(24), r2 = r1 + S(26), r3 = r2 + S(24);
    Mv(p, IDC_EX_CLEAR, cx1, r1, colW, S(20));
    Mv(p, IDC_EX_SUBFOLDER, cx2, r1, colW, S(20));
    int nl = LblW(p, IDC_EX_NAMES_LBL, S(88));
    Mv(p, IDC_EX_NAMES_LBL, cx1, r2 + S(3), nl, S(18));
    Mv(p, IDC_EX_NAMES_NETSH, cx1 + nl, r2, colW - nl, S(20));
    Mv(p, IDC_EX_NAMES_PLAIN, cx1 + nl, r3, colW - nl, S(20));
    Mv(p, IDC_EX_CSV, cx2, r2, colW, S(20));
    Mv(p, IDC_EX_OPENFOLDER, cx2, r3, colW, S(20));

    int expW = BtnW(p, IDC_EX_EXPORT, S(190)), brW = S(34);
    Mv(p, IDC_EX_DIR_LBL, m, yDir + S(4), lblW, S(18));
    Mv(p, IDC_EX_EXPORT, W - m - expW, yDir, expW, rowH);
    Mv(p, IDC_EX_BROWSE, W - m - expW - gap - brW, yDir, brW, rowH);
    Mv(p, IDC_EX_DIR, m + lblW, yDir + S(1), W - m - expW - gap - brW - S(6) - (m + lblW), S(23));
    InvalidateRect(p, nullptr, TRUE);
}

void LayoutImportPage(int W, int H)
{
    HWND p = g.pageIm;
    int m = S(10), rowH = S(25), gap = S(8), lblW = LblW(p, IDC_IM_SRC_LBL, S(100));
    int y = m;
    int relW = BtnW(p, IDC_IM_RELOAD, S(130)), filW = BtnW(p, IDC_IM_FILES, S(115)), folW = BtnW(p, IDC_IM_FOLDER, S(115));
    int xRel = W - m - relW, xFil = xRel - gap - filW, xFol = xFil - gap - folW;
    Mv(p, IDC_IM_SRC_LBL, m, y + S(4), lblW, S(18));
    Mv(p, IDC_IM_SRC, m + lblW, y + S(1), xFol - S(6) - (m + lblW), S(23));
    Mv(p, IDC_IM_FOLDER, xFol, y, folW, rowH);
    Mv(p, IDC_IM_FILES, xFil, y, filW, rowH);
    Mv(p, IDC_IM_RELOAD, xRel, y, relW, rowH);
    y += rowH + gap;

    int yImp = H - m - rowH;
    int gH = S(84);
    int gY = yImp - gap - gH;
    int yBtn = gY - gap - rowH;
    Mv(p, IDC_IM_LIST, m, y, W - 2 * m, std::max(S(60), yBtn - gap - y));
    int bw = std::max({ BtnW(p, IDC_IM_SELALL, S(135)), BtnW(p, IDC_IM_SELNONE, S(135)),
                        BtnW(p, IDC_IM_CLEARLIST, S(135)) });
    Mv(p, IDC_IM_SELALL, m, yBtn, bw, rowH);
    Mv(p, IDC_IM_SELNONE, m + bw + gap, yBtn, bw, rowH);
    Mv(p, IDC_IM_CLEARLIST, W - m - bw, yBtn, bw, rowH);

    Mv(p, IDC_IM_GROUP, m, gY, W - 2 * m, gH);
    int cx1 = m + S(12);
    int nl = std::max(LblW(p, IDC_IM_SCOPE_LBL, S(100)), LblW(p, IDC_IM_TARGET_LBL, S(100)));
    int r1 = gY + S(24), r2 = r1 + S(28);
    int allW = ChkW(p, IDC_IM_SCOPE_ALL, S(150)), userW = ChkW(p, IDC_IM_SCOPE_USER, S(330));
    int owW = ChkW(p, IDC_IM_OVERWRITE, S(280));
    Mv(p, IDC_IM_SCOPE_LBL, cx1, r1 + S(3), nl, S(18));
    Mv(p, IDC_IM_SCOPE_ALL, cx1 + nl, r1, allW, S(20));
    Mv(p, IDC_IM_SCOPE_USER, cx1 + nl + allW + S(10), r1, userW, S(20));
    int comboW = std::min(S(420), std::max(S(180), W - 2 * m - S(12) - nl - S(20) - owW - S(12)));
    Mv(p, IDC_IM_TARGET_LBL, cx1, r2 + S(3), nl, S(18));
    Mv(p, IDC_IM_TARGET, cx1 + nl, r2 - S(1), comboW, S(300));
    Mv(p, IDC_IM_OVERWRITE, cx1 + nl + comboW + S(20), r2 + S(1), owW, S(20));

    int impW = BtnW(p, IDC_IM_IMPORT, S(190));
    Mv(p, IDC_IM_IMPORT, W - m - impW, yImp, impW, rowH);
    InvalidateRect(p, nullptr, TRUE);
}

void Layout()
{
    RECT rc;
    GetClientRect(g.main, &rc);
    int W = rc.right, H = rc.bottom;
    if (W <= 0 || H <= 0) return;
    SendMessageW(g.status, WM_SIZE, 0, 0);
    RECT sr;
    GetWindowRect(g.status, &sr);
    int sbH = sr.bottom - sr.top;
    int parts[2] = { std::max(S(100), W - S(230)), -1 };
    SendMessageW(g.status, SB_SETPARTS, 2, (LPARAM)parts);

    int m = S(8), logH = S(118);
    int tabH = std::max(S(250), H - sbH - logH - 3 * m);
    MoveWindow(g.tab, m, m, W - 2 * m, tabH, TRUE);
    RECT tr{ m, m, W - m, m + tabH };
    TabCtrl_AdjustRect(g.tab, FALSE, &tr);
    int pw = tr.right - tr.left, ph = tr.bottom - tr.top;
    MoveWindow(g.pageEx, tr.left, tr.top, pw, ph, TRUE);
    MoveWindow(g.pageIm, tr.left, tr.top, pw, ph, TRUE);
    MoveWindow(g.log, m, m + tabH + m, W - 2 * m, logH, TRUE);
    LayoutExportPage(pw, ph);
    LayoutImportPage(pw, ph);
}

void ShowPage(int i)
{
    ShowWindow(g.pageEx, i == 0 ? SW_SHOW : SW_HIDE);
    ShowWindow(g.pageIm, i == 1 ? SW_SHOW : SW_HIDE);
    UpdateStatus();
}

void ScaleColumns(HWND lv, UINT from, UINT to)
{
    HWND hdr = ListView_GetHeader(lv);
    int n = Header_GetItemCount(hdr);
    for (int i = 0; i < n; ++i)
        ListView_SetColumnWidth(lv, i, MulDiv(ListView_GetColumnWidth(lv, i), (int)to, (int)from));
}

// ---------------------------------------------------------------- window procedures

LRESULT CALLBACK PageProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_COMMAND:
    case WM_NOTIFY:
    case WM_CONTEXTMENU:
        return SendMessageW(g.main, m, w, l);
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
        SetBkColor((HDC)w, g.pageColor);
        SetBkMode((HDC)w, TRANSPARENT);
        return (LRESULT)g.pageBrush;
    case WM_ERASEBKGND: {
        RECT r;
        GetClientRect(h, &r);
        FillRect((HDC)w, &r, g.pageBrush);
        return 1;
    }
    }
    return DefWindowProcW(h, m, w, l);
}

// ---------------------------------------------------------------- about dialog

struct AboutState { HFONT bold = nullptr; };

HWND AboutChild(HWND d, const wchar_t* cls, const std::wstring& text, DWORD style, int id,
                int x, int y, int w, int h, HFONT font)
{
    HWND c = CreateWindowExW(0, cls, text.c_str(), WS_CHILD | WS_VISIBLE | style, x, y, w, h, d,
                             (HMENU)(INT_PTR)id, g.inst, nullptr);
    SendMessageW(c, WM_SETFONT, (WPARAM)(font ? font : g.font), FALSE);
    SetWindowTextW(c, text.c_str());   // lay the text out again with the new font (SysLink)
    return c;
}

std::wstring LinkMarkup(const std::wstring& url, const std::wstring& text)
{
    return L"<a href=\"" + url + L"\">" + text + L"</a>";
}

INT_PTR CALLBACK AboutProc(HWND d, UINT m, WPARAM w, LPARAM l)
{
    AboutState* st = reinterpret_cast<AboutState*>(GetWindowLongPtrW(d, DWLP_USER));
    switch (m) {
    case WM_INITDIALOG: {
        st = new AboutState;
        SetWindowLongPtrW(d, DWLP_USER, (LONG_PTR)st);
        SetWindowTextW(d, T(S_ABOUT_TITLE));
        st->bold = CreateFontW(-MulDiv(12, (int)g.dpi, 72), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

        const std::wstring title = std::wstring(L"FixSomeBits WLANTool ") + FSBW_VERSION_W;
        const std::wstring copyright = L"Copyright (c) 2026 Markus Debus";
        struct Row { const wchar_t* label; std::wstring url, text; } rows[3] = {
            { T(S_ABOUT_PROJECT), kProjectUrl, kProjectUrl },
            { T(S_ABOUT_WEBSITE), kWebsiteUrl, L"www.fixsomebits.net" },
            { T(S_ABOUT_CONTACT), std::wstring(L"mailto:") + kMailAddr, kMailAddr },
        };

        int mg = S(16), gap = S(6), lh = LineHeight(g.font), icon = GetSystemMetrics(SM_CXICON);
        int x0 = mg + icon + S(16);
        int labelW = 0, linkW = 0;
        for (const Row& r : rows) {
            labelW = std::max(labelW, TextWidth(g.font, r.label, false));
            linkW = std::max(linkW, TextWidth(g.font, r.text, false));
        }
        int colW = std::max({ S(400), TextWidth(st->bold, title, false), TextWidth(g.font, T(S_ABOUT_DESC), false),
                              labelW + S(10) + linkW + S(4) });

        AboutChild(d, L"STATIC", L"", SS_ICON, IDC_AB_ICON, mg, mg, icon, icon, nullptr);
        SendDlgItemMessageW(d, IDC_AB_ICON, STM_SETICON, (WPARAM)g.iconBig, 0);

        int y = mg;
        int th = LineHeight(st->bold);
        AboutChild(d, L"STATIC", title, SS_NOPREFIX, IDC_STATIC, x0, y, colW, th, st->bold);
        y += th + S(2);
        int dh = TextHeight(g.font, T(S_ABOUT_DESC), colW);
        AboutChild(d, L"STATIC", T(S_ABOUT_DESC), SS_NOPREFIX, IDC_STATIC, x0, y, colW, dh, nullptr);
        y += dh + S(12);
        AboutChild(d, L"STATIC", copyright, SS_NOPREFIX, IDC_STATIC, x0, y, colW, lh, nullptr);
        y += lh + S(12);
        for (int i = 0; i < 3; ++i) {
            AboutChild(d, L"STATIC", rows[i].label, SS_NOPREFIX, IDC_STATIC, x0, y, labelW + S(4), lh + S(2), nullptr);
            AboutChild(d, L"SysLink", LinkMarkup(rows[i].url, rows[i].text), WS_TABSTOP, IDC_AB_LINK1 + i,
                       x0 + labelW + S(10), y, colW - labelW - S(10), lh + S(2), nullptr);
            y += lh + S(6);
        }
        y += S(8);
        int lich = TextHeight(g.font, T(S_ABOUT_LICENSE), colW);
        AboutChild(d, L"STATIC", T(S_ABOUT_LICENSE), SS_NOPREFIX, IDC_STATIC, x0, y, colW, lich, nullptr);
        y += lich + S(16);

        int bw = std::max(S(88), TextWidth(g.font, L"OK") + S(24)), bh = S(26);
        int cw = x0 + colW + mg;
        HWND ok = AboutChild(d, L"BUTTON", L"OK", WS_TABSTOP | BS_DEFPUSHBUTTON, IDOK, cw - mg - bw, y, bw, bh, nullptr);
        int ch = y + bh + mg - gap;

        RECT r{ 0, 0, cw, ch };
        AdjustWindowRectEx(&r, (DWORD)GetWindowLongW(d, GWL_STYLE), FALSE, (DWORD)GetWindowLongW(d, GWL_EXSTYLE));
        int ww = r.right - r.left, wh = r.bottom - r.top;
        RECT pr;
        GetWindowRect(g.main, &pr);
        SetWindowPos(d, nullptr, pr.left + (pr.right - pr.left - ww) / 2, pr.top + (pr.bottom - pr.top - wh) / 3,
                     ww, wh, SWP_NOZORDER);
        SetFocus(ok);
        return FALSE;
    }
    case WM_NOTIFY: {
        const NMHDR* n = reinterpret_cast<const NMHDR*>(l);
        if ((n->code == NM_CLICK || n->code == NM_RETURN) && n->idFrom >= IDC_AB_LINK1 && n->idFrom <= IDC_AB_LINK3) {
            const NMLINK* link = reinterpret_cast<const NMLINK*>(l);
            ShellExecuteW(d, L"open", link->item.szUrl, nullptr, nullptr, SW_SHOWNORMAL);
            return TRUE;
        }
        break;
    }
    case WM_COMMAND:
        if (LOWORD(w) == IDOK || LOWORD(w) == IDCANCEL) { EndDialog(d, LOWORD(w)); return TRUE; }
        break;
    case WM_DESTROY:
        if (st) {
            if (st->bold) DeleteObject(st->bold);
            delete st;
            SetWindowLongPtrW(d, DWLP_USER, 0);
        }
        break;
    }
    return FALSE;
}

void ShowAbout()
{
    // empty in-memory template; the controls are created and sized in WM_INITDIALOG
    struct alignas(4) {
        DLGTEMPLATE t;
        WORD menu, cls, title;
    } tpl{};
    tpl.t.style = DS_MODALFRAME | WS_POPUP | WS_CAPTION | WS_SYSMENU;
    tpl.t.cx = 200;
    tpl.t.cy = 100;
    DialogBoxIndirectParamW(g.inst, &tpl.t, g.main, AboutProc, 0);
}

void OnCommand(int id, int code)
{
    if (id >= IDM_LANG_FIRST && id <= IDM_LANG_LAST) {
        int n = 0;
        const LangInfo* langs = LangList(&n);
        if (id - IDM_LANG_FIRST < n) SetLanguage(langs[id - IDM_LANG_FIRST].code);
        return;
    }
    switch (id) {
    case IDC_EX_ADAPTER:
        if (code == CBN_SELCHANGE) FillExportList();
        break;
    case IDC_EX_REFRESH:
    case IDM_REFRESH:
        ReloadProfiles(true);
        break;
    case IDC_EX_SHOWKEYS:
        if (code == BN_CLICKED) { FillExportList(); FillImportList(); }
        break;
    case IDC_EX_SELALL:
    case IDC_EX_SELNONE:
    case IDC_IM_SELALL:
    case IDC_IM_SELNONE: {
        HWND lv = Ctl(id == IDC_EX_SELALL || id == IDC_EX_SELNONE ? IDC_EX_LIST : IDC_IM_LIST);
        bool on = id == IDC_EX_SELALL || id == IDC_IM_SELALL;
        int n = ListView_GetItemCount(lv);
        for (int i = 0; i < n; ++i) ListView_SetCheckState(lv, i, on);
        break;
    }
    case IDC_EX_DELETE: OnDelete(); break;
    case IDC_EX_BROWSE: {
        std::wstring dir = Trim(GetText(Ctl(IDC_EX_DIR)));
        if (BrowseFolder(T(S_DLG_EXPORT_DIR), dir)) SetWindowTextW(Ctl(IDC_EX_DIR), dir.c_str());
        break;
    }
    case IDC_EX_EXPORT: OnExport(); break;
    case IDC_IM_FOLDER: {
        std::wstring dir = Trim(GetText(Ctl(IDC_IM_SRC)));
        if (FileExists(dir)) dir = dir.substr(0, dir.find_last_of(L'\\'));
        if (BrowseFolder(T(S_DLG_IMPORT_DIR), dir)) {
            SetWindowTextW(Ctl(IDC_IM_SRC), dir.c_str());
            LoadImportFolder(dir);
        }
        break;
    }
    case IDC_IM_FILES: {
        std::wstring dir = Trim(GetText(Ctl(IDC_IM_SRC)));
        if (FileExists(dir)) dir = dir.substr(0, dir.find_last_of(L'\\'));
        auto files = BrowseFiles(dir);
        if (!files.empty()) {
            std::wstring folder = files[0].substr(0, files[0].find_last_of(L'\\'));
            SetWindowTextW(Ctl(IDC_IM_SRC), folder.c_str());
            AddImportFiles(files, false, folder);
        }
        break;
    }
    case IDC_IM_RELOAD: {
        std::wstring src = Trim(GetText(Ctl(IDC_IM_SRC)));
        if (DirExists(src)) LoadImportFolder(src);
        else if (FileExists(src)) AddImportFiles({ src }, true, src);
        else Msg(T(S_MSG_NOSOURCE), MB_ICONWARNING);
        break;
    }
    case IDC_IM_CLEARLIST:
        g.imports.clear();
        FillImportList();
        break;
    case IDC_IM_IMPORT: OnImport(); break;

    case IDM_CLEARLOG: SetWindowTextW(g.log, L""); break;
    case IDM_EXIT: PostMessageW(g.main, WM_CLOSE, 0, 0); break;
    case IDM_LANG_AUTO: SetLanguage(L"auto"); break;
    case IDM_CMDLINE: {
        MSGBOXPARAMSW mp{};
        mp.cbSize = sizeof(mp);
        mp.hwndOwner = g.main;
        mp.lpszText = T(S_CMDLINE_TEXT);
        mp.lpszCaption = T(S_CMDLINE_TITLE);
        mp.dwStyle = MB_OK | MB_ICONINFORMATION;
        MessageBoxIndirectW(&mp);
        break;
    }
    case IDM_PROJECT: ShellExecuteW(g.main, L"open", kProjectUrl, nullptr, nullptr, SW_SHOWNORMAL); break;
    case IDM_ABOUT: ShowAbout(); break;
    }
}

LRESULT OnNotify(NMHDR* nh)
{
    if (nh->idFrom == IDC_TAB && nh->code == TCN_SELCHANGE) {
        ShowPage(TabCtrl_GetCurSel(g.tab));
        return 0;
    }
    if (nh->idFrom != IDC_EX_LIST && nh->idFrom != IDC_IM_LIST) return 0;
    HWND lv = nh->hwndFrom;
    int which = nh->idFrom == IDC_EX_LIST ? 0 : 1;
    switch (nh->code) {
    case LVN_ITEMCHANGED: {
        const NMLISTVIEW* nm = reinterpret_cast<const NMLISTVIEW*>(nh);
        if (g.populating || nm->iItem < 0 || !(nm->uChanged & LVIF_STATE) ||
            !((nm->uNewState ^ nm->uOldState) & LVIS_STATEIMAGEMASK))
            break;
        bool on = ((nm->uNewState & LVIS_STATEIMAGEMASK) >> 12) == 2;
        size_t idx = (size_t)ItemParam(lv, nm->iItem);
        if (which == 0 && idx < g.profiles.size()) {
            if (on) g.exUnchecked.erase(ExKey(g.profiles[idx]));
            else g.exUnchecked.insert(ExKey(g.profiles[idx]));
        } else if (which == 1 && idx < g.imports.size()) {
            if (on) g.imUnchecked.erase(ToLower(g.imports[idx].path));
            else g.imUnchecked.insert(ToLower(g.imports[idx].path));
        }
        UpdateStatus();
        break;
    }
    case LVN_COLUMNCLICK: {
        const NMLISTVIEW* nm = reinterpret_cast<const NMLISTVIEW*>(nh);
        if (g.sortCol[which] == nm->iSubItem) g.sortAsc[which] = !g.sortAsc[which];
        else { g.sortCol[which] = nm->iSubItem; g.sortAsc[which] = true; }
        SortList(which);
        break;
    }
    case NM_DBLCLK:
        ShowItemXml(lv, reinterpret_cast<const NMITEMACTIVATE*>(nh)->iItem);
        break;
    }
    return 0;
}

LRESULT CALLBACK MainProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_CREATE: {
        g.main = h;
        g.dpi = DpiOf(h);
        CreateFonts();
        g.pageColor = GetSysColor(IsAppThemed() ? COLOR_WINDOW : COLOR_BTNFACE);
        g.pageBrush = CreateSolidBrush(g.pageColor);
        CreateMenus();

        g.tab = CreateWindowExW(0, WC_TABCONTROLW, L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_TABSTOP,
                                0, 0, 10, 10, h, (HMENU)(INT_PTR)IDC_TAB, g.inst, nullptr);
        SendMessageW(g.tab, WM_SETFONT, (WPARAM)g.font, FALSE);
        TCITEMW ti{};
        ti.mask = TCIF_TEXT;
        ti.pszText = const_cast<LPWSTR>(T(S_TAB_EXPORT));
        TabCtrl_InsertItem(g.tab, 0, &ti);
        ti.pszText = const_cast<LPWSTR>(T(S_TAB_IMPORT));
        TabCtrl_InsertItem(g.tab, 1, &ti);

        g.pageEx = CreateWindowExW(WS_EX_CONTROLPARENT, kPageClass, L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
                                   0, 0, 10, 10, h, (HMENU)(INT_PTR)IDC_PAGE_EX, g.inst, nullptr);
        g.pageIm = CreateWindowExW(WS_EX_CONTROLPARENT, kPageClass, L"", WS_CHILD | WS_CLIPSIBLINGS,
                                   0, 0, 10, 10, h, (HMENU)(INT_PTR)IDC_PAGE_IM, g.inst, nullptr);
        g.log = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE |
                                ES_READONLY | ES_AUTOVSCROLL | WS_TABSTOP,
                                0, 0, 10, 10, h, (HMENU)(INT_PTR)IDC_LOG, g.inst, nullptr);
        SendMessageW(g.log, EM_SETLIMITTEXT, 0, 0);
        g.status = CreateWindowExW(0, STATUSCLASSNAMEW, nullptr, WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
                                   0, 0, 0, 0, h, (HMENU)(INT_PTR)IDC_STATUS, g.inst, nullptr);
        // the tab control must lie below the pages
        SetWindowPos(g.tab, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

        CreateExportPage();
        CreateImportPage();
        ApplyFont();
        LoadSettings();

        DragAcceptFiles(h, TRUE);
        // allow drag & drop from a non-elevated Explorer into an elevated instance
        ChangeWindowMessageFilterEx(h, WM_DROPFILES, MSGFLT_ALLOW, nullptr);
        ChangeWindowMessageFilterEx(h, WM_COPYDATA, MSGFLT_ALLOW, nullptr);
        ChangeWindowMessageFilterEx(h, 0x0049 /* WM_COPYGLOBALDATA */, MSGFLT_ALLOW, nullptr);
        return 0;
    }
    case WM_SIZE:
        Layout();
        return 0;
    case WM_GETMINMAXINFO: {
        MINMAXINFO* mi = reinterpret_cast<MINMAXINFO*>(l);
        mi->ptMinTrackSize.x = S(820);
        mi->ptMinTrackSize.y = S(560);
        return 0;
    }
    case WM_DPICHANGED: {
        UINT old = g.dpi;
        g.dpi = HIWORD(w);
        CreateFonts();
        ApplyFont();
        ScaleColumns(Ctl(IDC_EX_LIST), old, g.dpi);
        ScaleColumns(Ctl(IDC_IM_LIST), old, g.dpi);
        const RECT* r = reinterpret_cast<const RECT*>(l);
        SetWindowPos(h, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        Layout();
        return 0;
    }
    case WM_COMMAND:
        OnCommand(LOWORD(w), HIWORD(w));
        return 0;
    case WM_NOTIFY:
        return OnNotify(reinterpret_cast<NMHDR*>(l));
    case WM_CONTEXTMENU: {
        HWND src = (HWND)w;
        int id = GetDlgCtrlID(src);
        if (id == IDC_EX_LIST || id == IDC_IM_LIST) {
            ShowContextMenu(src, l);
            return 0;
        }
        break;
    }
    case WM_DROPFILES:
        OnDropFiles((HDROP)w);
        return 0;
    case WM_CTLCOLORSTATIC:
        if ((HWND)l == g.log) {
            SetBkColor((HDC)w, GetSysColor(COLOR_WINDOW));
            SetTextColor((HDC)w, GetSysColor(COLOR_WINDOWTEXT));
            return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
        }
        break;
    case WM_SETTINGCHANGE:
    case WM_THEMECHANGED:
    case WM_SYSCOLORCHANGE:
        if (g.pageBrush) DeleteObject(g.pageBrush);
        g.pageColor = GetSysColor(IsAppThemed() ? COLOR_WINDOW : COLOR_BTNFACE);
        g.pageBrush = CreateSolidBrush(g.pageColor);
        InvalidateRect(h, nullptr, TRUE);
        break;
    case WM_CLOSE:
        SaveSettings();
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

} // namespace

int RunGui(HINSTANCE inst, int nShow)
{
    g.inst = inst;
    g.elevated = IsElevated();

    INITCOMMONCONTROLSEX icc{ sizeof(icc), ICC_LISTVIEW_CLASSES | ICC_TAB_CLASSES | ICC_BAR_CLASSES | ICC_STANDARD_CLASSES |
                                                ICC_LINK_CLASS };
    InitCommonControlsEx(&icc);

    g.iconBig = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON, GetSystemMetrics(SM_CXICON),
                                  GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
    g.iconSmall = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
                                    GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MainProc;
    wc.hInstance = inst;
    wc.hIcon = g.iconBig;
    wc.hIconSm = g.iconSmall;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = kMainClass;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = PageProc;
    wc.hIcon = nullptr;
    wc.hIconSm = nullptr;
    wc.hbrBackground = nullptr;
    wc.lpszClassName = kPageClass;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = XmlProc;
    wc.hIcon = g.iconBig;
    wc.hIconSm = g.iconSmall;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = kXmlClass;
    RegisterClassExW(&wc);

    std::wstring title = std::wstring(L"FixSomeBits WLANTool ") + FSBW_VERSION_W;
    if (g.elevated) title += L" (Administrator)";
    HWND h = CreateWindowExW(WS_EX_CONTROLPARENT, kMainClass, title.c_str(), WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                             CW_USEDEFAULT, CW_USEDEFAULT, 1000, 700, nullptr, nullptr, inst, nullptr);
    if (!h) return 1;

    int showCmd = nShow;
    if (!RestorePlacement(showCmd)) {
        RECT wa{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
        int w = std::min(S(1040), (int)(wa.right - wa.left));
        int hh = std::min(S(740), (int)(wa.bottom - wa.top));
        SetWindowPos(h, nullptr, wa.left + (wa.right - wa.left - w) / 2, wa.top + (wa.bottom - wa.top - hh) / 2,
                     w, hh, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    ShowWindow(h, showCmd);
    UpdateWindow(h);

    Log(Fmt(T(S_LOG_START), FSBW_VERSION_W,
            (ComputerName() + (g.elevated ? L", Administrator" : L"")).c_str()));
    ReloadProfiles(true);
    std::wstring importDir = Trim(GetText(Ctl(IDC_IM_SRC)));
    if (DirExists(importDir) && !ListXmlFiles(importDir).empty()) LoadImportFolder(importDir);
    ShowPage(0);
    SetFocus(Ctl(IDC_EX_LIST));

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_KEYDOWN) {
            HWND root = GetAncestor(msg.hwnd, GA_ROOT);
            if (msg.wParam == VK_ESCAPE && root && IsXmlViewer(root)) {
                DestroyWindow(root);
                continue;
            }
            if (root == g.main && msg.wParam == VK_F5) {
                ReloadProfiles(true);
                continue;
            }
            if (root == g.main && msg.wParam == VK_TAB && (GetKeyState(VK_CONTROL) & 0x8000)) {
                int next = 1 - TabCtrl_GetCurSel(g.tab);
                TabCtrl_SetCurSel(g.tab, next);
                ShowPage(next);
                continue;
            }
        }
        if (IsDialogMessageW(g.main, &msg)) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g.font) DeleteObject(g.font);
    if (g.mono) DeleteObject(g.mono);
    if (g.pageBrush) DeleteObject(g.pageBrush);
    return (int)msg.wParam;
}
