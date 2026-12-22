// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - English texts (English), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Saved profiles / Export" },
{ S_TAB_IMPORT, L"Import" },
{ S_LBL_ADAPTER, L"WLAN adapter:" },
{ S_ADAPTER_ALL, L"All adapters" },
{ S_BTN_REFRESH, L"&Refresh" },
{ S_CHK_SHOWKEYS, L"&Show passwords" },
{ S_COL_PROFILE, L"Profile" },
{ S_COL_SSID, L"SSID" },
{ S_COL_AUTH, L"Security" },
{ S_COL_ENC, L"Encryption" },
{ S_COL_KEY, L"Password" },
{ S_COL_MODE, L"Connect" },
{ S_COL_SCOPE, L"Applies to" },
{ S_COL_ADAPTER, L"Adapter" },
{ S_COL_FILE, L"File" },
{ S_COL_STATUS, L"Status" },
{ S_BTN_SELALL, L"Check &all" },
{ S_BTN_SELNONE, L"Check &none" },
{ S_BTN_DELETE, L"&Delete checked..." },
{ S_GRP_EXPORT, L"Export options" },
{ S_CHK_CLEAR, L"Export passwords as &plain text (key=clear)" },
{ S_CHK_SUBFOLDER, L"Create s&ubfolder with computer name and date" },
{ S_LBL_NAMES, L"File names:" },
{ S_RAD_NETSH, L"like netsh (Adapter-Profile.xml)" },
{ S_RAD_PLAIN, L"profile name only (Profile.xml)" },
{ S_CHK_CSV, L"Save &overview as CSV file" },
{ S_CHK_OPENFOLDER, L"Open target &folder after export" },
{ S_LBL_TARGETDIR, L"Target folder:" },
{ S_BTN_EXPORT, L"&Export checked" },
{ S_LBL_SOURCE, L"Source:" },
{ S_BTN_FOLDER, L"F&older..." },
{ S_BTN_FILES, L"F&iles..." },
{ S_BTN_RELOAD, L"Re&load" },
{ S_BTN_CLEARLIST, L"&Clear list" },
{ S_GRP_IMPORT, L"Import options" },
{ S_LBL_SCOPE, L"Applies to:" },
{ S_RAD_ALLUSERS, L"All &users" },
{ S_RAD_CURUSER, L"Current user only (user=&current)" },
{ S_LBL_TARGETIF, L"Target adapter:" },
{ S_CHK_OVERWRITE, L"O&verwrite existing profiles" },
{ S_BTN_IMPORT, L"&Import checked" },
{ S_KEY_ENCRYPTED, L"(encrypted)" },
{ S_KEY_8021X, L"(802.1X)" },
{ S_KEY_OPEN, L"-" },
{ S_MODE_AUTO, L"automatic" },
{ S_MODE_MANUAL, L"manual" },
{ S_SCOPE_ALL, L"All users" },
{ S_SCOPE_USER, L"Current user" },
{ S_SCOPE_GPO, L"Group Policy" },
{ S_AUTH_OPEN, L"Open" },
{ S_ST_NEW, L"new" },
{ S_ST_EXISTS, L"already exists" },
{ S_ST_IMPORTED, L"imported" },
{ S_ST_SKIPPED, L"skipped (already exists)" },
{ S_ST_ERROR, L"Error: %ls" },
{ S_ST_INVALID, L"not a WLAN profile file" },
{ S_ST_PARTIAL, L"partly imported (%d of %d adapters)" },
{ S_STATUS_ADMIN, L"Running as administrator - passwords can be read in plain text" },
{ S_STATUS_NOADMIN, L"Without administrator rights - passwords can only be read in encrypted form" },
{ S_STATUS_PROFILES, L"%d profiles, %d checked" },
{ S_STATUS_FILES, L"%d files, %d checked" },
{ S_MENU_FILE, L"&File" },
{ S_MENU_REFRESH, L"&Refresh\tF5" },
{ S_MENU_EXIT, L"E&xit" },
{ S_MENU_LANG, L"&Language" },
{ S_MENU_LANG_AUTO, L"&Automatic (Windows language)" },
{ S_MENU_HELP, L"&Help" },
{ S_MENU_CMDLINE, L"&Command line options..." },
{ S_MENU_PROJECT, L"&Project page on GitHub" },
{ S_MENU_ABOUT, L"&About WLANTool..." },
{ S_CTX_COPYKEY, L"Copy &password" },
{ S_CTX_COPYSSID, L"Copy &SSID" },
{ S_CTX_SHOWXML, L"Show profile &XML..." },
{ S_CTX_REMOVE, L"&Remove from list" },
{ S_CTX_CLEARLOG, L"&Clear log" },
{ S_MSG_NOWLAN, L"No WLAN adapter was found (or the \"WLAN AutoConfig\" service is not running)." },
{ S_MSG_WLANOPEN_FAIL, L"The WLAN API could not be opened: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Please check at least one entry first." },
{ S_MSG_NODIR, L"Please enter a target folder." },
{ S_MSG_NOSOURCE, L"Please enter a source folder or select files." },
{ S_MSG_CONFIRM_DELETE, L"Do you really want to delete %d WLAN profile(s) from this computer?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"This cannot be undone - export the profiles first if you might need them again." },
{ S_MSG_CLEAR_NOADMIN, L"Passwords can only be read in plain text with administrator rights, and WLANTool is running without them.\n"
    L"\n"
    L"The exported files will contain encrypted keys that can only be imported on this computer.\n"
    L"\n"
    L"Export anyway?" },
{ S_MSG_CREATEDIR_FAIL, L"The folder \"%ls\" could not be created: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool will be restarted to change the language." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profiles can only be imported if a WLAN adapter is present." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls started (%ls)." },
{ S_LOG_ADAPTERS, L"%d WLAN adapter(s) and %d profile(s) found." },
{ S_LOG_EXPORTED, L"Exported: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Error exporting \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Export finished: %d of %d profile(s) saved to \"%ls\"." },
{ S_LOG_CSV, L"Overview saved: %ls" },
{ S_LOG_IMPORTED, L"Imported: \"%ls\" on %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Error importing \"%ls\" on %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Skipped: \"%ls\" already exists on %ls." },
{ S_LOG_IMPORT_DONE, L"Import finished: %d imported, %d skipped, %d error(s)." },
{ S_LOG_DELETED, L"Deleted: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Error deleting \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d profile file(s) read from \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Note: \"%ls\" contains an encrypted key - it can only be imported on the computer it was exported from." },
{ S_LOG_INVALID_FILE, L"Not a WLAN profile: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Note: not running as administrator - the passwords are exported in encrypted form." },
{ S_LOG_PROFILE_ERR, L"Profile \"%ls\" on %ls could not be read: %ls" },
{ S_DLG_EXPORT_DIR, L"Select the target folder for the export" },
{ S_DLG_IMPORT_DIR, L"Select a folder containing WLAN profiles (*.xml)" },
{ S_DLG_XML_FILTER, L"WLAN profiles (*.xml)" },
{ S_DLG_ALL_FILTER, L"All files (*.*)" },
{ S_XML_TITLE, L"Profile XML - %ls" },
{ S_ABOUT_TITLE, L"About WLANTool" },
{ S_ABOUT_DESC, L"Back up, restore and manage WLAN profiles" },
{ S_ABOUT_LICENSE, L"Free software under the GNU General Public License v3.0 or later with additional terms (section 7), see LICENSE and NOTICE.\n"
    L"This program comes with ABSOLUTELY NO WARRANTY." },
{ S_ABOUT_PROJECT, L"Project page:" },
{ S_ABOUT_WEBSITE, L"Website:" },
{ S_ABOUT_CONTACT, L"Contact:" },
{ S_CMDLINE_TITLE, L"Command line options" },
{ S_CSV_HEADER, L"Profile;SSID;Security;Encryption;Password;Connect;Applies to;Adapter;File" },
{ S_CSV_NAME, L"WLAN-Profiles.csv" },
{ S_CLI_NOADMIN, L"Warning: no administrator rights - passwords are exported in encrypted form." },
{ S_CLI_UNKNOWN, L"Unknown parameter: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"WLAN adapter \"%ls\" not found." },
{ S_CLI_NOPROFILES, L"No WLAN profiles found." },
{ S_CLI_NOFILES, L"No profile files (*.xml) found in \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (administrator rights required?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                       start the program (asks for administrator rights)\n"
    L"WLANTool.exe /list                 list the saved profiles\n"
    L"WLANTool.exe /export <folder>      export all profiles\n"
    L"WLANTool.exe /import <folder|file> import profile files (*.xml)\n"
    L"WLANTool.exe /delete <profile>     delete a profile\n"
    L"WLANTool.exe /noelevate            start without administrator rights\n"
    L"\n"
    L"Options:\n"
    L"  /clear          export passwords in plain text (key=clear, needs admin rights)\n"
    L"  /plainnames     file names without adapter name (Profile.xml)\n"
    L"  /subfolder      create a subfolder <computer>_<date>\n"
    L"  /csv            additionally save an overview as CSV\n"
    L"  /user           import for the current user only (user=current)\n"
    L"  /overwrite      overwrite existing profiles when importing\n"
    L"  /adapter:<name> only this adapter (name or description)\n"
    L"  /lang:xx        language (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Exit code: 0 = OK, 1 = partly failed, 2 = error.\n"
    L"Use  start \"\" /wait WLANTool.exe ...  in a command prompt to wait for the program." },
