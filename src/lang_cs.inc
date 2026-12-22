// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Czech texts (Čeština), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Uložené profily / Export" },
{ S_TAB_IMPORT, L"Import" },
{ S_LBL_ADAPTER, L"Adaptér Wi-Fi:" },
{ S_ADAPTER_ALL, L"Všechny adaptéry" },
{ S_BTN_REFRESH, L"&Aktualizovat" },
{ S_CHK_SHOWKEYS, L"Zobrazit &hesla" },
{ S_COL_PROFILE, L"Profil" },
{ S_COL_AUTH, L"Zabezpečení" },
{ S_COL_ENC, L"Šifrování" },
{ S_COL_KEY, L"Heslo" },
{ S_COL_MODE, L"Připojení" },
{ S_COL_SCOPE, L"Platí pro" },
{ S_COL_ADAPTER, L"Adaptér" },
{ S_COL_FILE, L"Soubor" },
{ S_COL_STATUS, L"Stav" },
{ S_BTN_SELALL, L"Označit &vše" },
{ S_BTN_SELNONE, L"&Zrušit označení" },
{ S_BTN_DELETE, L"&Odstranit označené..." },
{ S_GRP_EXPORT, L"Možnosti exportu" },
{ S_CHK_CLEAR, L"Exportovat hesla jako &prostý text (key=clear)" },
{ S_CHK_SUBFOLDER, L"Vytvořit pod&složku s názvem počítače a datem" },
{ S_LBL_NAMES, L"Názvy souborů:" },
{ S_RAD_NETSH, L"jako netsh (Adaptér-Profil.xml)" },
{ S_RAD_PLAIN, L"jen název profilu (Profil.xml)" },
{ S_CHK_CSV, L"Uložit přehled jako soubor &CSV" },
{ S_CHK_OPENFOLDER, L"Po exportu o&tevřít cílovou složku" },
{ S_LBL_TARGETDIR, L"Cílová složka:" },
{ S_BTN_EXPORT, L"&Exportovat označené" },
{ S_LBL_SOURCE, L"Zdroj:" },
{ S_BTN_FOLDER, L"&Složka..." },
{ S_BTN_FILES, L"Soubo&ry..." },
{ S_BTN_RELOAD, L"Znovu &načíst" },
{ S_BTN_CLEARLIST, L"Vy&prázdnit seznam" },
{ S_GRP_IMPORT, L"Možnosti importu" },
{ S_LBL_SCOPE, L"Platí pro:" },
{ S_RAD_ALLUSERS, L"Všichni &uživatelé" },
{ S_RAD_CURUSER, L"Jen &aktuální uživatel (user=current)" },
{ S_LBL_TARGETIF, L"Cílový adaptér:" },
{ S_CHK_OVERWRITE, L"Přepsat &existující profily" },
{ S_BTN_IMPORT, L"&Importovat označené" },
{ S_KEY_ENCRYPTED, L"(šifrováno)" },
{ S_MODE_AUTO, L"automaticky" },
{ S_MODE_MANUAL, L"ručně" },
{ S_SCOPE_ALL, L"Všichni uživatelé" },
{ S_SCOPE_USER, L"Aktuální uživatel" },
{ S_SCOPE_GPO, L"Zásady skupiny" },
{ S_AUTH_OPEN, L"Otevřené" },
{ S_ST_NEW, L"nový" },
{ S_ST_EXISTS, L"již existuje" },
{ S_ST_IMPORTED, L"importováno" },
{ S_ST_SKIPPED, L"přeskočeno (již existuje)" },
{ S_ST_ERROR, L"Chyba: %ls" },
{ S_ST_INVALID, L"není soubor profilu Wi-Fi" },
{ S_ST_PARTIAL, L"importováno částečně (%d z %d adaptérů)" },
{ S_STATUS_ADMIN, L"Spuštěno jako správce - hesla lze číst jako prostý text" },
{ S_STATUS_NOADMIN, L"Bez oprávnění správce - hesla lze číst jen v šifrované podobě" },
{ S_STATUS_PROFILES, L"Profily: %d, označeno: %d" },
{ S_STATUS_FILES, L"Soubory: %d, označeno: %d" },
{ S_MENU_FILE, L"&Soubor" },
{ S_MENU_REFRESH, L"&Aktualizovat\tF5" },
{ S_MENU_EXIT, L"&Konec" },
{ S_MENU_LANG, L"&Jazyk" },
{ S_MENU_LANG_AUTO, L"&Automaticky (jazyk Windows)" },
{ S_MENU_HELP, L"&Nápověda" },
{ S_MENU_CMDLINE, L"&Parametry příkazového řádku..." },
{ S_MENU_PROJECT, L"Stránka projektu na &GitHubu" },
{ S_MENU_ABOUT, L"&O aplikaci WLANTool..." },
{ S_CTX_COPYKEY, L"Kopírovat &heslo" },
{ S_CTX_COPYSSID, L"Kopírovat &SSID" },
{ S_CTX_SHOWXML, L"Zobrazit &XML profilu..." },
{ S_CTX_REMOVE, L"O&debrat ze seznamu" },
{ S_CTX_CLEARLOG, L"&Vymazat protokol" },
{ S_MSG_NOWLAN, L"Nebyl nalezen žádný adaptér Wi-Fi (nebo neběží služba \"Automatická konfigurace sítě WLAN\")." },
{ S_MSG_WLANOPEN_FAIL, L"Rozhraní WLAN API nelze otevřít: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Nejprve označte alespoň jednu položku." },
{ S_MSG_NODIR, L"Zadejte cílovou složku." },
{ S_MSG_NOSOURCE, L"Zadejte zdrojovou složku nebo vyberte soubory." },
{ S_MSG_CONFIRM_DELETE, L"Opravdu chcete z tohoto počítače odstranit profily Wi-Fi (počet: %d)?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Tuto akci nelze vrátit zpět - pokud profily můžete ještě potřebovat, nejprve je exportujte." },
{ S_MSG_CLEAR_NOADMIN, L"Hesla lze číst jako prostý text jen s oprávněním správce a WLANTool běží bez něj.\n"
    L"\n"
    L"Exportované soubory budou obsahovat šifrované klíče, které lze importovat jen na tomto počítači.\n"
    L"\n"
    L"Přesto exportovat?" },
{ S_MSG_CREATEDIR_FAIL, L"Složku \"%ls\" nelze vytvořit: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool se kvůli změně jazyka restartuje." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profily lze importovat jen tehdy, když je k dispozici adaptér Wi-Fi." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls spuštěn (%ls)." },
{ S_LOG_ADAPTERS, L"Nalezeno adaptérů Wi-Fi: %d, profilů: %d." },
{ S_LOG_EXPORTED, L"Exportováno: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Chyba při exportu \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Export dokončen: uloženo %d z %d profilů do \"%ls\"." },
{ S_LOG_CSV, L"Přehled uložen: %ls" },
{ S_LOG_IMPORTED, L"Importováno: \"%ls\" na %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Chyba při importu \"%ls\" na %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Přeskočeno: \"%ls\" již na %ls existuje." },
{ S_LOG_IMPORT_DONE, L"Import dokončen: importováno %d, přeskočeno %d, chyb %d." },
{ S_LOG_DELETED, L"Odstraněno: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Chyba při odstraňování \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"Načteno souborů profilů: %d ze složky \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Upozornění: \"%ls\" obsahuje šifrovaný klíč - import je možný jen na počítači, ze kterého byl exportován." },
{ S_LOG_INVALID_FILE, L"Není profil Wi-Fi: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Upozornění: chybí oprávnění správce - hesla budou exportována v šifrované podobě." },
{ S_LOG_PROFILE_ERR, L"Profil \"%ls\" na %ls nelze načíst: %ls" },
{ S_DLG_EXPORT_DIR, L"Vyberte cílovou složku pro export" },
{ S_DLG_IMPORT_DIR, L"Vyberte složku s profily Wi-Fi (*.xml)" },
{ S_DLG_XML_FILTER, L"Profily Wi-Fi (*.xml)" },
{ S_DLG_ALL_FILTER, L"Všechny soubory (*.*)" },
{ S_XML_TITLE, L"XML profilu - %ls" },
{ S_ABOUT_TITLE, L"O aplikaci WLANTool" },
{ S_ABOUT_DESC, L"Zálohování, obnovení a správa profilů Wi-Fi" },
{ S_ABOUT_LICENSE, L"Svobodný software pod licencí GNU General Public License v3.0 nebo novější s dodatečnými podmínkami (oddíl 7), viz LICENSE a NOTICE.\n"
    L"Tento program je poskytován BEZ JAKÉKOLI ZÁRUKY." },
{ S_ABOUT_PROJECT, L"Stránka projektu:" },
{ S_ABOUT_WEBSITE, L"Web:" },
{ S_ABOUT_CONTACT, L"Kontakt:" },
{ S_CMDLINE_TITLE, L"Parametry příkazového řádku" },
{ S_CSV_HEADER, L"Profil;SSID;Zabezpečení;Šifrování;Heslo;Připojení;Platí pro;Adaptér;Soubor" },
{ S_CSV_NAME, L"Profily-WiFi.csv" },
{ S_CLI_NOADMIN, L"Upozornění: chybí oprávnění správce - hesla budou exportována v šifrované podobě." },
{ S_CLI_UNKNOWN, L"Neznámý parametr: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Adaptér Wi-Fi \"%ls\" nebyl nalezen." },
{ S_CLI_NOPROFILES, L"Nebyly nalezeny žádné profily Wi-Fi." },
{ S_CLI_NOFILES, L"Ve složce \"%ls\" nebyly nalezeny žádné soubory profilů (*.xml)." },
{ S_ACCESS_DENIED_HINT, L" (je potřeba oprávnění správce?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                         spustit program (vyžádá oprávnění správce)\n"
    L"WLANTool.exe /list                   vypsat uložené profily\n"
    L"WLANTool.exe /export <složka>        exportovat všechny profily\n"
    L"WLANTool.exe /import <složka|soubor> importovat soubory profilů (*.xml)\n"
    L"WLANTool.exe /delete <profil>        odstranit profil\n"
    L"WLANTool.exe /noelevate              spustit bez oprávnění správce\n"
    L"\n"
    L"Možnosti:\n"
    L"  /clear           exportovat hesla jako prostý text (key=clear, vyžaduje oprávnění správce)\n"
    L"  /plainnames      názvy souborů bez názvu adaptéru (Profil.xml)\n"
    L"  /subfolder       vytvořit podsložku <počítač>_<datum>\n"
    L"  /csv             navíc uložit přehled ve formátu CSV\n"
    L"  /user            importovat jen pro aktuálního uživatele (user=current)\n"
    L"  /overwrite       při importu přepsat existující profily\n"
    L"  /adapter:<název> jen tento adaptér (název nebo popis)\n"
    L"  /lang:xx         jazyk (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Návratový kód: 0 = OK, 1 = částečně neúspěšné, 2 = chyba.\n"
    L"V příkazovém řádku použijte  start \"\" /wait WLANTool.exe ...  aby se počkalo na dokončení programu." },
