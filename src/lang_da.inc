// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Danish texts (Dansk), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Gemte profiler / Eksport" },
{ S_TAB_IMPORT, L"Import" },
{ S_LBL_ADAPTER, L"Wi-Fi-adapter:" },
{ S_ADAPTER_ALL, L"Alle adaptere" },
{ S_BTN_REFRESH, L"&Opdater" },
{ S_CHK_SHOWKEYS, L"Vis &adgangskoder" },
{ S_COL_PROFILE, L"Profil" },
{ S_COL_AUTH, L"Sikkerhed" },
{ S_COL_ENC, L"Kryptering" },
{ S_COL_KEY, L"Adgangskode" },
{ S_COL_MODE, L"Forbind" },
{ S_COL_SCOPE, L"Gælder for" },
{ S_COL_ADAPTER, L"Adapter" },
{ S_COL_FILE, L"Fil" },
{ S_COL_STATUS, L"Status" },
{ S_BTN_SELALL, L"Markér a&lle" },
{ S_BTN_SELNONE, L"Markér &ingen" },
{ S_BTN_DELETE, L"&Slet markerede..." },
{ S_GRP_EXPORT, L"Eksportindstillinger" },
{ S_CHK_CLEAR, L"Eksportér adgangskoder som &klartekst (key=clear)" },
{ S_CHK_SUBFOLDER, L"Opret &undermappe med computernavn og dato" },
{ S_LBL_NAMES, L"Filnavne:" },
{ S_RAD_NETSH, L"som netsh (Adapter-Profil.xml)" },
{ S_RAD_PLAIN, L"kun profilnavn (Profil.xml)" },
{ S_CHK_CSV, L"Gem oversig&t som CSV-fil" },
{ S_CHK_OPENFOLDER, L"Åbn &destinationsmappen efter eksport" },
{ S_LBL_TARGETDIR, L"Destinationsmappe:" },
{ S_BTN_EXPORT, L"&Eksportér markerede" },
{ S_LBL_SOURCE, L"Kilde:" },
{ S_BTN_FOLDER, L"&Mappe..." },
{ S_BTN_FILES, L"&Filer..." },
{ S_BTN_RELOAD, L"Indlæs i&gen" },
{ S_BTN_CLEARLIST, L"&Tøm listen" },
{ S_GRP_IMPORT, L"Importindstillinger" },
{ S_LBL_SCOPE, L"Gælder for:" },
{ S_RAD_ALLUSERS, L"Alle &brugere" },
{ S_RAD_CURUSER, L"Kun aktuel bruger (user=&current)" },
{ S_LBL_TARGETIF, L"Destinationsadapter:" },
{ S_CHK_OVERWRITE, L"&Overskriv eksisterende profiler" },
{ S_BTN_IMPORT, L"Im&portér markerede" },
{ S_KEY_ENCRYPTED, L"(krypteret)" },
{ S_MODE_AUTO, L"automatisk" },
{ S_MODE_MANUAL, L"manuel" },
{ S_SCOPE_ALL, L"Alle brugere" },
{ S_SCOPE_USER, L"Aktuel bruger" },
{ S_SCOPE_GPO, L"Gruppepolitik" },
{ S_AUTH_OPEN, L"Åben" },
{ S_ST_NEW, L"ny" },
{ S_ST_EXISTS, L"findes allerede" },
{ S_ST_IMPORTED, L"importeret" },
{ S_ST_SKIPPED, L"sprunget over (findes allerede)" },
{ S_ST_ERROR, L"Fejl: %ls" },
{ S_ST_INVALID, L"ikke en Wi-Fi-profilfil" },
{ S_ST_PARTIAL, L"delvist importeret (%d af %d adaptere)" },
{ S_STATUS_ADMIN, L"Kører som administrator - adgangskoder kan læses i klartekst" },
{ S_STATUS_NOADMIN, L"Uden administratorrettigheder - adgangskoder kan kun læses i krypteret form" },
{ S_STATUS_PROFILES, L"%d profiler, %d markeret" },
{ S_STATUS_FILES, L"%d filer, %d markeret" },
{ S_MENU_FILE, L"&Filer" },
{ S_MENU_REFRESH, L"&Opdater\tF5" },
{ S_MENU_EXIT, L"&Afslut" },
{ S_MENU_LANG, L"&Sprog" },
{ S_MENU_LANG_AUTO, L"&Automatisk (Windows-sprog)" },
{ S_MENU_HELP, L"&Hjælp" },
{ S_MENU_CMDLINE, L"&Kommandolinjeindstillinger..." },
{ S_MENU_PROJECT, L"&Projektside på GitHub" },
{ S_MENU_ABOUT, L"&Om WLANTool..." },
{ S_CTX_COPYKEY, L"Kopiér &adgangskode" },
{ S_CTX_COPYSSID, L"Kopiér &SSID" },
{ S_CTX_SHOWXML, L"Vis profil-&XML..." },
{ S_CTX_REMOVE, L"&Fjern fra listen" },
{ S_CTX_CLEARLOG, L"&Ryd log" },
{ S_MSG_NOWLAN, L"Der blev ikke fundet nogen Wi-Fi-adapter (eller tjenesten \"Automatisk WLAN-konfiguration\" kører ikke)." },
{ S_MSG_WLANOPEN_FAIL, L"WLAN-API'en kunne ikke åbnes: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Markér først mindst én post." },
{ S_MSG_NODIR, L"Angiv en destinationsmappe." },
{ S_MSG_NOSOURCE, L"Angiv en kildemappe, eller vælg filer." },
{ S_MSG_CONFIRM_DELETE, L"Vil du virkelig slette %d Wi-Fi-profil(er) fra denne computer?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Det kan ikke fortrydes - eksportér profilerne først, hvis du måske skal bruge dem igen." },
{ S_MSG_CLEAR_NOADMIN, L"Adgangskoder kan kun læses i klartekst med administratorrettigheder, og WLANTool kører uden dem.\n"
    L"\n"
    L"De eksporterede filer vil indeholde krypterede nøgler, som kun kan importeres på denne computer.\n"
    L"\n"
    L"Eksportér alligevel?" },
{ S_MSG_CREATEDIR_FAIL, L"Mappen \"%ls\" kunne ikke oprettes: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool genstartes for at skifte sprog." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profiler kan kun importeres, hvis der findes en Wi-Fi-adapter." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls startet (%ls)." },
{ S_LOG_ADAPTERS, L"%d Wi-Fi-adapter(e) og %d profil(er) fundet." },
{ S_LOG_EXPORTED, L"Eksporteret: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Fejl ved eksport af \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Eksport fuldført: %d af %d profil(er) gemt i \"%ls\"." },
{ S_LOG_CSV, L"Oversigt gemt: %ls" },
{ S_LOG_IMPORTED, L"Importeret: \"%ls\" på %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Fejl ved import af \"%ls\" på %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Sprunget over: \"%ls\" findes allerede på %ls." },
{ S_LOG_IMPORT_DONE, L"Import fuldført: %d importeret, %d sprunget over, %d fejl." },
{ S_LOG_DELETED, L"Slettet: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Fejl ved sletning af \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d profilfil(er) indlæst fra \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Bemærk: \"%ls\" indeholder en krypteret nøgle - den kan kun importeres på den computer, den blev eksporteret fra." },
{ S_LOG_INVALID_FILE, L"Ikke en Wi-Fi-profil: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Bemærk: ingen administratorrettigheder - adgangskoderne eksporteres i krypteret form." },
{ S_LOG_PROFILE_ERR, L"Profilen \"%ls\" på %ls kunne ikke læses: %ls" },
{ S_DLG_EXPORT_DIR, L"Vælg destinationsmappen til eksporten" },
{ S_DLG_IMPORT_DIR, L"Vælg en mappe med Wi-Fi-profiler (*.xml)" },
{ S_DLG_XML_FILTER, L"Wi-Fi-profiler (*.xml)" },
{ S_DLG_ALL_FILTER, L"Alle filer (*.*)" },
{ S_XML_TITLE, L"Profil-XML - %ls" },
{ S_ABOUT_TITLE, L"Om WLANTool" },
{ S_ABOUT_DESC, L"Sikkerhedskopiér, gendan og administrer Wi-Fi-profiler" },
{ S_ABOUT_LICENSE, L"Fri software under GNU General Public License v3.0 eller nyere med yderligere vilkår (afsnit 7), se LICENSE og NOTICE.\n"
    L"Dette program leveres UDEN NOGEN FORM FOR GARANTI." },
{ S_ABOUT_PROJECT, L"Projektside:" },
{ S_ABOUT_WEBSITE, L"Websted:" },
{ S_ABOUT_CONTACT, L"Kontakt:" },
{ S_CMDLINE_TITLE, L"Kommandolinjeindstillinger" },
{ S_CSV_HEADER, L"Profil;SSID;Sikkerhed;Kryptering;Adgangskode;Forbind;Gælder for;Adapter;Fil" },
{ S_CSV_NAME, L"WiFi-profiler.csv" },
{ S_CLI_NOADMIN, L"Advarsel: ingen administratorrettigheder - adgangskoderne eksporteres i krypteret form." },
{ S_CLI_UNKNOWN, L"Ukendt parameter: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Wi-Fi-adapteren \"%ls\" blev ikke fundet." },
{ S_CLI_NOPROFILES, L"Der blev ikke fundet nogen Wi-Fi-profiler." },
{ S_CLI_NOFILES, L"Der blev ikke fundet nogen profilfiler (*.xml) i \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (kræves administratorrettigheder?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                       start programmet (beder om administratorrettigheder)\n"
    L"WLANTool.exe /list                 vis de gemte profiler\n"
    L"WLANTool.exe /export <mappe>       eksportér alle profiler\n"
    L"WLANTool.exe /import <mappe|fil>   importér profilfiler (*.xml)\n"
    L"WLANTool.exe /delete <profil>      slet en profil\n"
    L"WLANTool.exe /noelevate            start uden administratorrettigheder\n"
    L"\n"
    L"Indstillinger:\n"
    L"  /clear          eksportér adgangskoder i klartekst (key=clear, kræver administratorrettigheder)\n"
    L"  /plainnames     filnavne uden adapternavn (Profil.xml)\n"
    L"  /subfolder      opret en undermappe <computer>_<dato>\n"
    L"  /csv            gem også en oversigt som CSV\n"
    L"  /user           importér kun for den aktuelle bruger (user=current)\n"
    L"  /overwrite      overskriv eksisterende profiler ved import\n"
    L"  /adapter:<navn> kun denne adapter (navn eller beskrivelse)\n"
    L"  /lang:xx        sprog (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Afslutningskode: 0 = OK, 1 = delvist mislykket, 2 = fejl.\n"
    L"Brug  start \"\" /wait WLANTool.exe ...  i en kommandoprompt for at vente på programmet." },
