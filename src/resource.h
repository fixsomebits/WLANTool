// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - resource and control IDs
// Copyright (c) 2026 Markus Debus
#pragma once

#define IDI_APP 1

#ifndef IDC_STATIC
#define IDC_STATIC (-1)
#endif

// version (keep in sync with res/app.rc and res/app.manifest)
#define FSBW_VERSION_W L"1.3.8"

// ---- export page ----
#define IDC_EX_ADAPTER_LBL   1001
#define IDC_EX_ADAPTER       1002
#define IDC_EX_REFRESH       1003
#define IDC_EX_SHOWKEYS      1004
#define IDC_EX_LIST          1005
#define IDC_EX_SELALL        1006
#define IDC_EX_SELNONE       1007
#define IDC_EX_DELETE        1008
#define IDC_EX_GROUP         1009
#define IDC_EX_CLEAR         1010
#define IDC_EX_SUBFOLDER     1011
#define IDC_EX_NAMES_LBL     1012
#define IDC_EX_NAMES_NETSH   1013
#define IDC_EX_NAMES_PLAIN   1014
#define IDC_EX_CSV           1015
#define IDC_EX_OPENFOLDER    1016
#define IDC_EX_DIR_LBL       1017
#define IDC_EX_DIR           1018
#define IDC_EX_BROWSE        1019
#define IDC_EX_EXPORT        1020

// ---- import page ----
#define IDC_IM_SRC_LBL       1101
#define IDC_IM_SRC           1102
#define IDC_IM_FOLDER        1103
#define IDC_IM_FILES         1104
#define IDC_IM_RELOAD        1105
#define IDC_IM_LIST          1106
#define IDC_IM_SELALL        1107
#define IDC_IM_SELNONE       1108
#define IDC_IM_CLEARLIST     1109
#define IDC_IM_GROUP         1110
#define IDC_IM_SCOPE_LBL     1111
#define IDC_IM_SCOPE_ALL     1112
#define IDC_IM_SCOPE_USER    1113
#define IDC_IM_TARGET_LBL    1114
#define IDC_IM_TARGET        1115
#define IDC_IM_OVERWRITE     1116
#define IDC_IM_IMPORT        1117

// ---- main window ----
#define IDC_TAB              1201
#define IDC_LOG              1202
#define IDC_STATUS           1203
#define IDC_PAGE_EX          1204
#define IDC_PAGE_IM          1205

// ---- menu / context menu ----
#define IDM_REFRESH          2001
#define IDM_EXIT             2003
#define IDM_LANG_AUTO        2010
#define IDM_CMDLINE          2020
#define IDM_PROJECT          2021
#define IDM_ABOUT            2022
#define IDM_CTX_COPYKEY      2030
#define IDM_CTX_COPYSSID     2031
#define IDM_CTX_SHOWXML      2032
#define IDM_CTX_REMOVE       2033
#define IDM_CLEARLOG         2034
#define IDM_LANG_FIRST       2100   // + index in LangList()
#define IDM_LANG_LAST        2149

// ---- about dialog ----
#define IDC_AB_ICON          3001
#define IDC_AB_LINK1         3002
#define IDC_AB_LINK2         3003
#define IDC_AB_LINK3         3004
