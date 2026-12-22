// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Dutch texts (Nederlands), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Opgeslagen profielen / Exporteren" },
{ S_TAB_IMPORT, L"Importeren" },
{ S_LBL_ADAPTER, L"Wifi-adapter:" },
{ S_ADAPTER_ALL, L"Alle adapters" },
{ S_BTN_REFRESH, L"&Bijwerken" },
{ S_CHK_SHOWKEYS, L"&Wachtwoorden weergeven" },
{ S_COL_PROFILE, L"Profiel" },
{ S_COL_AUTH, L"Beveiliging" },
{ S_COL_ENC, L"Versleuteling" },
{ S_COL_KEY, L"Wachtwoord" },
{ S_COL_MODE, L"Verbinden" },
{ S_COL_SCOPE, L"Geldig voor" },
{ S_COL_ADAPTER, L"Adapter" },
{ S_COL_FILE, L"Bestand" },
{ S_COL_STATUS, L"Status" },
{ S_BTN_SELALL, L"&Alles aanvinken" },
{ S_BTN_SELNONE, L"&Niets aanvinken" },
{ S_BTN_DELETE, L"Aangevinkte &verwijderen..." },
{ S_GRP_EXPORT, L"Exportopties" },
{ S_CHK_CLEAR, L"Wachtwoorden als &platte tekst exporteren (key=clear)" },
{ S_CHK_SUBFOLDER, L"Sub&map met computernaam en datum maken" },
{ S_LBL_NAMES, L"Bestandsnamen:" },
{ S_RAD_NETSH, L"zoals netsh (Adapter-Profiel.xml)" },
{ S_RAD_PLAIN, L"alleen profielnaam (Profiel.xml)" },
{ S_CHK_CSV, L"&Overzicht als CSV-bestand opslaan" },
{ S_CHK_OPENFOLDER, L"&Doelmap na export openen" },
{ S_LBL_TARGETDIR, L"Doelmap:" },
{ S_BTN_EXPORT, L"Aangevinkte &exporteren" },
{ S_LBL_SOURCE, L"Bron:" },
{ S_BTN_FOLDER, L"&Map..." },
{ S_BTN_FILES, L"&Bestanden..." },
{ S_BTN_RELOAD, L"Opnieuw &lezen" },
{ S_BTN_CLEARLIST, L"Lijst &wissen" },
{ S_GRP_IMPORT, L"Importopties" },
{ S_LBL_SCOPE, L"Geldig voor:" },
{ S_RAD_ALLUSERS, L"Alle &gebruikers" },
{ S_RAD_CURUSER, L"Alleen huidige gebr&uiker (user=current)" },
{ S_LBL_TARGETIF, L"Doeladapter:" },
{ S_CHK_OVERWRITE, L"Bestaande profielen &overschrijven" },
{ S_BTN_IMPORT, L"Aangevinkte &importeren" },
{ S_KEY_ENCRYPTED, L"(versleuteld)" },
{ S_MODE_AUTO, L"automatisch" },
{ S_MODE_MANUAL, L"handmatig" },
{ S_SCOPE_ALL, L"Alle gebruikers" },
{ S_SCOPE_USER, L"Huidige gebruiker" },
{ S_SCOPE_GPO, L"Groepsbeleid" },
{ S_AUTH_OPEN, L"Open" },
{ S_ST_NEW, L"nieuw" },
{ S_ST_EXISTS, L"bestaat al" },
{ S_ST_IMPORTED, L"geïmporteerd" },
{ S_ST_SKIPPED, L"overgeslagen (bestaat al)" },
{ S_ST_ERROR, L"Fout: %ls" },
{ S_ST_INVALID, L"geen wifi-profielbestand" },
{ S_ST_PARTIAL, L"gedeeltelijk geïmporteerd (%d van %d adapters)" },
{ S_STATUS_ADMIN, L"Uitgevoerd als administrator - wachtwoorden kunnen als platte tekst worden gelezen" },
{ S_STATUS_NOADMIN, L"Zonder administratorrechten - wachtwoorden zijn alleen versleuteld leesbaar" },
{ S_STATUS_PROFILES, L"%d profielen, %d aangevinkt" },
{ S_STATUS_FILES, L"%d bestanden, %d aangevinkt" },
{ S_MENU_FILE, L"&Bestand" },
{ S_MENU_REFRESH, L"&Vernieuwen\tF5" },
{ S_MENU_EXIT, L"&Afsluiten" },
{ S_MENU_LANG, L"&Taal" },
{ S_MENU_LANG_AUTO, L"&Automatisch (Windows-taal)" },
{ S_MENU_HELP, L"&Help" },
{ S_MENU_CMDLINE, L"&Opdrachtregelopties..." },
{ S_MENU_PROJECT, L"&Projectpagina op GitHub" },
{ S_MENU_ABOUT, L"&Info over WLANTool..." },
{ S_CTX_COPYKEY, L"&Wachtwoord kopiëren" },
{ S_CTX_COPYSSID, L"&SSID kopiëren" },
{ S_CTX_SHOWXML, L"Profiel-&XML weergeven..." },
{ S_CTX_REMOVE, L"Uit lijst &verwijderen" },
{ S_CTX_CLEARLOG, L"Logboek &wissen" },
{ S_MSG_NOWLAN, L"Er is geen wifi-adapter gevonden (of de service \"WLAN AutoConfig\" is niet actief)." },
{ S_MSG_WLANOPEN_FAIL, L"De WLAN-API kan niet worden geopend: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Vink eerst ten minste één item aan." },
{ S_MSG_NODIR, L"Geef een doelmap op." },
{ S_MSG_NOSOURCE, L"Geef een bronmap op of selecteer bestanden." },
{ S_MSG_CONFIRM_DELETE, L"Wilt u echt %d wifi-profiel(en) van deze computer verwijderen?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Dit kan niet ongedaan worden gemaakt - exporteer de profielen eerst als u ze misschien nog nodig hebt." },
{ S_MSG_CLEAR_NOADMIN, L"Wachtwoorden kunnen alleen met administratorrechten als platte tekst worden gelezen, en WLANTool wordt zonder deze rechten uitgevoerd.\n"
    L"\n"
    L"De geëxporteerde bestanden bevatten dan versleutelde sleutels die alleen op deze computer kunnen worden geïmporteerd.\n"
    L"\n"
    L"Toch exporteren?" },
{ S_MSG_CREATEDIR_FAIL, L"De map \"%ls\" kan niet worden gemaakt: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool wordt opnieuw gestart om de taal te wijzigen." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profielen kunnen alleen worden geïmporteerd als er een wifi-adapter aanwezig is." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls gestart (%ls)." },
{ S_LOG_ADAPTERS, L"%d wifi-adapter(s) en %d profiel(en) gevonden." },
{ S_LOG_EXPORTED, L"Geëxporteerd: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Fout bij het exporteren van \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Export voltooid: %d van %d profiel(en) opgeslagen in \"%ls\"." },
{ S_LOG_CSV, L"Overzicht opgeslagen: %ls" },
{ S_LOG_IMPORTED, L"Geïmporteerd: \"%ls\" op %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Fout bij het importeren van \"%ls\" op %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Overgeslagen: \"%ls\" bestaat al op %ls." },
{ S_LOG_IMPORT_DONE, L"Import voltooid: %d geïmporteerd, %d overgeslagen, %d fout(en)." },
{ S_LOG_DELETED, L"Verwijderd: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Fout bij het verwijderen van \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d profielbestand(en) gelezen uit \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Let op: \"%ls\" bevat een versleutelde sleutel - importeren lukt alleen op de computer waarop is geëxporteerd." },
{ S_LOG_INVALID_FILE, L"Geen wifi-profiel: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Let op: geen administratorrechten - de wachtwoorden worden versleuteld geëxporteerd." },
{ S_LOG_PROFILE_ERR, L"Profiel \"%ls\" op %ls kan niet worden gelezen: %ls" },
{ S_DLG_EXPORT_DIR, L"Kies de doelmap voor de export" },
{ S_DLG_IMPORT_DIR, L"Kies een map met wifi-profielen (*.xml)" },
{ S_DLG_XML_FILTER, L"Wifi-profielen (*.xml)" },
{ S_DLG_ALL_FILTER, L"Alle bestanden (*.*)" },
{ S_XML_TITLE, L"Profiel-XML - %ls" },
{ S_ABOUT_TITLE, L"Info over WLANTool" },
{ S_ABOUT_DESC, L"Wifi-profielen back-uppen, terugzetten en beheren" },
{ S_ABOUT_LICENSE, L"Vrije software onder de GNU General Public License v3.0 of later met aanvullende voorwaarden (sectie 7), zie LICENSE en NOTICE.\n"
    L"Dit programma wordt geleverd ZONDER ENIGE GARANTIE." },
{ S_ABOUT_PROJECT, L"Projectpagina:" },
{ S_ABOUT_WEBSITE, L"Website:" },
{ S_ABOUT_CONTACT, L"Contact:" },
{ S_CMDLINE_TITLE, L"Opdrachtregelopties" },
{ S_CSV_HEADER, L"Profiel;SSID;Beveiliging;Versleuteling;Wachtwoord;Verbinden;Geldig voor;Adapter;Bestand" },
{ S_CSV_NAME, L"Wifi-profielen.csv" },
{ S_CLI_NOADMIN, L"Waarschuwing: geen administratorrechten - wachtwoorden worden versleuteld geëxporteerd." },
{ S_CLI_UNKNOWN, L"Onbekende parameter: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Wifi-adapter \"%ls\" niet gevonden." },
{ S_CLI_NOPROFILES, L"Geen wifi-profielen gevonden." },
{ S_CLI_NOFILES, L"Geen profielbestanden (*.xml) gevonden in \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (administratorrechten vereist?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                       programma starten (vraagt om administratorrechten)\n"
    L"WLANTool.exe /list                 opgeslagen profielen weergeven\n"
    L"WLANTool.exe /export <map>         alle profielen exporteren\n"
    L"WLANTool.exe /import <map|bestand> profielbestanden (*.xml) importeren\n"
    L"WLANTool.exe /delete <profiel>     een profiel verwijderen\n"
    L"WLANTool.exe /noelevate            starten zonder administratorrechten\n"
    L"\n"
    L"Opties:\n"
    L"  /clear          wachtwoorden als platte tekst exporteren (key=clear, administratorrechten nodig)\n"
    L"  /plainnames     bestandsnamen zonder adapternaam (Profiel.xml)\n"
    L"  /subfolder      submap <computer>_<datum> maken\n"
    L"  /csv            ook een overzicht als CSV opslaan\n"
    L"  /user           alleen voor de huidige gebruiker importeren (user=current)\n"
    L"  /overwrite      bestaande profielen bij importeren overschrijven\n"
    L"  /adapter:<naam> alleen deze adapter (naam of beschrijving)\n"
    L"  /lang:xx        taal (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Exitcode: 0 = OK, 1 = gedeeltelijk mislukt, 2 = fout.\n"
    L"Gebruik in een opdrachtprompt  start \"\" /wait WLANTool.exe ...  om op het programma te wachten." },
