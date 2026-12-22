// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Norwegian (Bokmål) texts (Norsk), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Lagrede profiler / Eksport" },
{ S_TAB_IMPORT, L"Import" },
{ S_LBL_ADAPTER, L"Wi-Fi-adapter:" },
{ S_ADAPTER_ALL, L"Alle adaptere" },
{ S_BTN_REFRESH, L"&Oppdater" },
{ S_CHK_SHOWKEYS, L"Vis &passord" },
{ S_COL_PROFILE, L"Profil" },
{ S_COL_AUTH, L"Sikkerhet" },
{ S_COL_ENC, L"Kryptering" },
{ S_COL_KEY, L"Passord" },
{ S_COL_MODE, L"Koble til" },
{ S_COL_SCOPE, L"Gjelder for" },
{ S_COL_ADAPTER, L"Adapter" },
{ S_COL_FILE, L"Fil" },
{ S_COL_STATUS, L"Status" },
{ S_BTN_SELALL, L"Merk a&lle" },
{ S_BTN_SELNONE, L"Merk &ingen" },
{ S_BTN_DELETE, L"&Slett merkede..." },
{ S_GRP_EXPORT, L"Eksportalternativer" },
{ S_CHK_CLEAR, L"Eksporter passord som &klartekst (key=clear)" },
{ S_CHK_SUBFOLDER, L"Opprett &undermappe med datamaskinnavn og dato" },
{ S_LBL_NAMES, L"Filnavn:" },
{ S_RAD_NETSH, L"som netsh (Adapter-Profil.xml)" },
{ S_RAD_PLAIN, L"bare profilnavn (Profil.xml)" },
{ S_CHK_CSV, L"Lagre oversik&t som CSV-fil" },
{ S_CHK_OPENFOLDER, L"Åpne &målmappen etter eksport" },
{ S_LBL_TARGETDIR, L"Målmappe:" },
{ S_BTN_EXPORT, L"&Eksporter merkede" },
{ S_LBL_SOURCE, L"Kilde:" },
{ S_BTN_FOLDER, L"&Mappe..." },
{ S_BTN_FILES, L"&Filer..." },
{ S_BTN_RELOAD, L"Les inn i&gjen" },
{ S_BTN_CLEARLIST, L"&Tøm listen" },
{ S_GRP_IMPORT, L"Importalternativer" },
{ S_LBL_SCOPE, L"Gjelder for:" },
{ S_RAD_ALLUSERS, L"Alle &brukere" },
{ S_RAD_CURUSER, L"Bare gjeldende bruker (user=&current)" },
{ S_LBL_TARGETIF, L"Måladapter:" },
{ S_CHK_OVERWRITE, L"&Overskriv eksisterende profiler" },
{ S_BTN_IMPORT, L"Im&porter merkede" },
{ S_KEY_ENCRYPTED, L"(kryptert)" },
{ S_MODE_AUTO, L"automatisk" },
{ S_MODE_MANUAL, L"manuelt" },
{ S_SCOPE_ALL, L"Alle brukere" },
{ S_SCOPE_USER, L"Gjeldende bruker" },
{ S_SCOPE_GPO, L"Gruppepolicy" },
{ S_AUTH_OPEN, L"Åpen" },
{ S_ST_NEW, L"ny" },
{ S_ST_EXISTS, L"finnes allerede" },
{ S_ST_IMPORTED, L"importert" },
{ S_ST_SKIPPED, L"hoppet over (finnes allerede)" },
{ S_ST_ERROR, L"Feil: %ls" },
{ S_ST_INVALID, L"ikke en Wi-Fi-profilfil" },
{ S_ST_PARTIAL, L"delvis importert (%d av %d adaptere)" },
{ S_STATUS_ADMIN, L"Kjører som administrator - passord kan leses i klartekst" },
{ S_STATUS_NOADMIN, L"Uten administratorrettigheter - passord kan bare leses i kryptert form" },
{ S_STATUS_PROFILES, L"%d profiler, %d merket" },
{ S_STATUS_FILES, L"%d filer, %d merket" },
{ S_MENU_FILE, L"&Fil" },
{ S_MENU_REFRESH, L"&Oppdater\tF5" },
{ S_MENU_EXIT, L"&Avslutt" },
{ S_MENU_LANG, L"&Språk" },
{ S_MENU_LANG_AUTO, L"&Automatisk (Windows-språk)" },
{ S_MENU_HELP, L"&Hjelp" },
{ S_MENU_CMDLINE, L"&Kommandolinjealternativer..." },
{ S_MENU_PROJECT, L"&Prosjektside på GitHub" },
{ S_MENU_ABOUT, L"&Om WLANTool..." },
{ S_CTX_COPYKEY, L"Kopier &passord" },
{ S_CTX_COPYSSID, L"Kopier &SSID" },
{ S_CTX_SHOWXML, L"Vis profil-&XML..." },
{ S_CTX_REMOVE, L"&Fjern fra listen" },
{ S_CTX_CLEARLOG, L"&Tøm logg" },
{ S_MSG_NOWLAN, L"Fant ingen Wi-Fi-adapter (eller tjenesten \"Automatisk WLAN-konfigurasjon\" kjører ikke)." },
{ S_MSG_WLANOPEN_FAIL, L"WLAN-API-et kunne ikke åpnes: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Merk minst én oppføring først." },
{ S_MSG_NODIR, L"Angi en målmappe." },
{ S_MSG_NOSOURCE, L"Angi en kildemappe eller velg filer." },
{ S_MSG_CONFIRM_DELETE, L"Vil du virkelig slette %d Wi-Fi-profil(er) fra denne datamaskinen?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Dette kan ikke angres - eksporter profilene først hvis du kan få bruk for dem igjen." },
{ S_MSG_CLEAR_NOADMIN, L"Passord kan bare leses i klartekst med administratorrettigheter, og WLANTool kjører uten dem.\n"
    L"\n"
    L"De eksporterte filene vil inneholde krypterte nøkler som bare kan importeres på denne datamaskinen.\n"
    L"\n"
    L"Eksportere likevel?" },
{ S_MSG_CREATEDIR_FAIL, L"Mappen \"%ls\" kunne ikke opprettes: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool startes på nytt for å bytte språk." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profiler kan bare importeres hvis det finnes en Wi-Fi-adapter." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls startet (%ls)." },
{ S_LOG_ADAPTERS, L"Fant %d Wi-Fi-adapter(e) og %d profil(er)." },
{ S_LOG_EXPORTED, L"Eksportert: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Feil ved eksport av \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Eksport fullført: %d av %d profil(er) lagret i \"%ls\"." },
{ S_LOG_CSV, L"Oversikt lagret: %ls" },
{ S_LOG_IMPORTED, L"Importert: \"%ls\" på %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Feil ved import av \"%ls\" på %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Hoppet over: \"%ls\" finnes allerede på %ls." },
{ S_LOG_IMPORT_DONE, L"Import fullført: %d importert, %d hoppet over, %d feil." },
{ S_LOG_DELETED, L"Slettet: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Feil ved sletting av \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d profilfil(er) lest fra \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Merk: \"%ls\" inneholder en kryptert nøkkel - den kan bare importeres på datamaskinen den ble eksportert fra." },
{ S_LOG_INVALID_FILE, L"Ikke en Wi-Fi-profil: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Merk: ingen administratorrettigheter - passordene eksporteres i kryptert form." },
{ S_LOG_PROFILE_ERR, L"Profilen \"%ls\" på %ls kunne ikke leses: %ls" },
{ S_DLG_EXPORT_DIR, L"Velg målmappen for eksporten" },
{ S_DLG_IMPORT_DIR, L"Velg en mappe med Wi-Fi-profiler (*.xml)" },
{ S_DLG_XML_FILTER, L"Wi-Fi-profiler (*.xml)" },
{ S_DLG_ALL_FILTER, L"Alle filer (*.*)" },
{ S_XML_TITLE, L"Profil-XML - %ls" },
{ S_ABOUT_TITLE, L"Om WLANTool" },
{ S_ABOUT_DESC, L"Sikkerhetskopier, gjenopprett og administrer Wi-Fi-profiler" },
{ S_ABOUT_LICENSE, L"Fri programvare under GNU General Public License v3.0 eller nyere med tilleggsvilkår (avsnitt 7), se LICENSE og NOTICE.\n"
    L"Dette programmet leveres UTEN NOEN FORM FOR GARANTI." },
{ S_ABOUT_PROJECT, L"Prosjektside:" },
{ S_ABOUT_WEBSITE, L"Nettsted:" },
{ S_ABOUT_CONTACT, L"Kontakt:" },
{ S_CMDLINE_TITLE, L"Kommandolinjealternativer" },
{ S_CSV_HEADER, L"Profil;SSID;Sikkerhet;Kryptering;Passord;Koble til;Gjelder for;Adapter;Fil" },
{ S_CSV_NAME, L"WiFi-profiler.csv" },
{ S_CLI_NOADMIN, L"Advarsel: ingen administratorrettigheter - passordene eksporteres i kryptert form." },
{ S_CLI_UNKNOWN, L"Ukjent parameter: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Fant ikke Wi-Fi-adapteren \"%ls\"." },
{ S_CLI_NOPROFILES, L"Fant ingen Wi-Fi-profiler." },
{ S_CLI_NOFILES, L"Fant ingen profilfiler (*.xml) i \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (kreves administratorrettigheter?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                       start programmet (ber om administratorrettigheter)\n"
    L"WLANTool.exe /list                 vis lagrede profiler\n"
    L"WLANTool.exe /export <mappe>       eksporter alle profiler\n"
    L"WLANTool.exe /import <mappe|fil>   importer profilfiler (*.xml)\n"
    L"WLANTool.exe /delete <profil>      slett en profil\n"
    L"WLANTool.exe /noelevate            start uten administratorrettigheter\n"
    L"\n"
    L"Alternativer:\n"
    L"  /clear          eksporter passord i klartekst (key=clear, krever administratorrettigheter)\n"
    L"  /plainnames     filnavn uten adapternavn (Profil.xml)\n"
    L"  /subfolder      opprett en undermappe <datamaskin>_<dato>\n"
    L"  /csv            lagre også en oversikt som CSV\n"
    L"  /user           importer bare for gjeldende bruker (user=current)\n"
    L"  /overwrite      overskriv eksisterende profiler ved import\n"
    L"  /adapter:<navn> bare denne adapteren (navn eller beskrivelse)\n"
    L"  /lang:xx        språk (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Avslutningskode: 0 = OK, 1 = delvis mislykket, 2 = feil.\n"
    L"Bruk  start \"\" /wait WLANTool.exe ...  i en ledetekst for å vente på programmet." },
