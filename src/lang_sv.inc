// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Swedish texts (Svenska), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Sparade profiler / Export" },
{ S_TAB_IMPORT, L"Import" },
{ S_LBL_ADAPTER, L"Wi-Fi-adapter:" },
{ S_ADAPTER_ALL, L"Alla adaptrar" },
{ S_BTN_REFRESH, L"&Uppdatera" },
{ S_CHK_SHOWKEYS, L"Visa &lösenord" },
{ S_COL_PROFILE, L"Profil" },
{ S_COL_AUTH, L"Säkerhet" },
{ S_COL_ENC, L"Kryptering" },
{ S_COL_KEY, L"Lösenord" },
{ S_COL_MODE, L"Anslut" },
{ S_COL_SCOPE, L"Gäller för" },
{ S_COL_ADAPTER, L"Adapter" },
{ S_COL_FILE, L"Fil" },
{ S_COL_STATUS, L"Status" },
{ S_BTN_SELALL, L"Markera &alla" },
{ S_BTN_SELNONE, L"Markera &inga" },
{ S_BTN_DELETE, L"&Ta bort markerade..." },
{ S_GRP_EXPORT, L"Exportalternativ" },
{ S_CHK_CLEAR, L"Exportera lösenord som &klartext (key=clear)" },
{ S_CHK_SUBFOLDER, L"Skapa under&mapp med datornamn och datum" },
{ S_LBL_NAMES, L"Filnamn:" },
{ S_RAD_NETSH, L"som netsh (Adapter-Profil.xml)" },
{ S_RAD_PLAIN, L"endast profilnamn (Profil.xml)" },
{ S_CHK_CSV, L"Spara &översikt som CSV-fil" },
{ S_CHK_OPENFOLDER, L"Öppna målmappen efter e&xporten" },
{ S_LBL_TARGETDIR, L"Målmapp:" },
{ S_BTN_EXPORT, L"&Exportera markerade" },
{ S_LBL_SOURCE, L"Källa:" },
{ S_BTN_FOLDER, L"&Mapp..." },
{ S_BTN_FILES, L"&Filer..." },
{ S_BTN_RELOAD, L"Läs in i&gen" },
{ S_BTN_CLEARLIST, L"&Töm listan" },
{ S_GRP_IMPORT, L"Importalternativ" },
{ S_LBL_SCOPE, L"Gäller för:" },
{ S_RAD_ALLUSERS, L"Alla an&vändare" },
{ S_RAD_CURUSER, L"Endast aktuell användare (user=&current)" },
{ S_LBL_TARGETIF, L"Måladapter:" },
{ S_CHK_OVERWRITE, L"&Skriv över befintliga profiler" },
{ S_BTN_IMPORT, L"Im&portera markerade" },
{ S_KEY_ENCRYPTED, L"(krypterat)" },
{ S_MODE_AUTO, L"automatiskt" },
{ S_MODE_MANUAL, L"manuellt" },
{ S_SCOPE_ALL, L"Alla användare" },
{ S_SCOPE_USER, L"Aktuell användare" },
{ S_SCOPE_GPO, L"Grupprincip" },
{ S_AUTH_OPEN, L"Öppen" },
{ S_ST_NEW, L"ny" },
{ S_ST_EXISTS, L"finns redan" },
{ S_ST_IMPORTED, L"importerad" },
{ S_ST_SKIPPED, L"hoppades över (finns redan)" },
{ S_ST_ERROR, L"Fel: %ls" },
{ S_ST_INVALID, L"ingen Wi-Fi-profilfil" },
{ S_ST_PARTIAL, L"delvis importerad (%d av %d adaptrar)" },
{ S_STATUS_ADMIN, L"Körs som administratör - lösenord kan läsas i klartext" },
{ S_STATUS_NOADMIN, L"Utan administratörsbehörighet - lösenord kan bara läsas i krypterad form" },
{ S_STATUS_PROFILES, L"%d profiler, %d markerade" },
{ S_STATUS_FILES, L"%d filer, %d markerade" },
{ S_MENU_FILE, L"&Arkiv" },
{ S_MENU_REFRESH, L"&Uppdatera\tF5" },
{ S_MENU_EXIT, L"&Avsluta" },
{ S_MENU_LANG, L"&Språk" },
{ S_MENU_LANG_AUTO, L"&Automatiskt (Windows-språk)" },
{ S_MENU_HELP, L"&Hjälp" },
{ S_MENU_CMDLINE, L"&Kommandoradsalternativ..." },
{ S_MENU_PROJECT, L"&Projektsida på GitHub" },
{ S_MENU_ABOUT, L"&Om WLANTool..." },
{ S_CTX_COPYKEY, L"Kopiera &lösenord" },
{ S_CTX_COPYSSID, L"Kopiera &SSID" },
{ S_CTX_SHOWXML, L"Visa profilens &XML..." },
{ S_CTX_REMOVE, L"Ta &bort från listan" },
{ S_CTX_CLEARLOG, L"&Rensa loggen" },
{ S_MSG_NOWLAN, L"Ingen Wi-Fi-adapter hittades (eller så körs inte tjänsten \"Automatisk WLAN-konfiguration\")." },
{ S_MSG_WLANOPEN_FAIL, L"WLAN-API:t kunde inte öppnas: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Markera minst en post först." },
{ S_MSG_NODIR, L"Ange en målmapp." },
{ S_MSG_NOSOURCE, L"Ange en källmapp eller välj filer." },
{ S_MSG_CONFIRM_DELETE, L"Vill du verkligen ta bort %d Wi-Fi-profil(er) från den här datorn?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Det går inte att ångra - exportera profilerna först om du kan behöva dem igen." },
{ S_MSG_CLEAR_NOADMIN, L"Lösenord kan bara läsas i klartext med administratörsbehörighet, och WLANTool körs utan den.\n"
    L"\n"
    L"De exporterade filerna innehåller då krypterade nycklar som bara kan importeras på den här datorn.\n"
    L"\n"
    L"Exportera ändå?" },
{ S_MSG_CREATEDIR_FAIL, L"Mappen \"%ls\" kunde inte skapas: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool startas om för att byta språk." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profiler kan bara importeras om det finns en Wi-Fi-adapter." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls startad (%ls)." },
{ S_LOG_ADAPTERS, L"Hittade %d Wi-Fi-adapter(rar) och %d profil(er)." },
{ S_LOG_EXPORTED, L"Exporterad: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Fel vid export av \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Export klar: %d av %d profil(er) sparade i \"%ls\"." },
{ S_LOG_CSV, L"Översikt sparad: %ls" },
{ S_LOG_IMPORTED, L"Importerad: \"%ls\" på %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Fel vid import av \"%ls\" på %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Hoppades över: \"%ls\" finns redan på %ls." },
{ S_LOG_IMPORT_DONE, L"Import klar: %d importerade, %d överhoppade, %d fel." },
{ S_LOG_DELETED, L"Borttagen: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Fel vid borttagning av \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d profilfil(er) lästa från \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Obs! \"%ls\" innehåller en krypterad nyckel - den kan bara importeras på datorn där den exporterades." },
{ S_LOG_INVALID_FILE, L"Ingen Wi-Fi-profil: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Obs! Ingen administratörsbehörighet - lösenorden exporteras i krypterad form." },
{ S_LOG_PROFILE_ERR, L"Profilen \"%ls\" på %ls kunde inte läsas: %ls" },
{ S_DLG_EXPORT_DIR, L"Välj målmapp för exporten" },
{ S_DLG_IMPORT_DIR, L"Välj en mapp med Wi-Fi-profiler (*.xml)" },
{ S_DLG_XML_FILTER, L"Wi-Fi-profiler (*.xml)" },
{ S_DLG_ALL_FILTER, L"Alla filer (*.*)" },
{ S_XML_TITLE, L"Profil-XML - %ls" },
{ S_ABOUT_TITLE, L"Om WLANTool" },
{ S_ABOUT_DESC, L"Säkerhetskopiera, återställ och hantera Wi-Fi-profiler" },
{ S_ABOUT_LICENSE, L"Fri programvara under GNU General Public License v3.0 eller senare med ytterligare villkor (avsnitt 7), se LICENSE och NOTICE.\n"
    L"Detta program levereras UTAN NÅGON SOM HELST GARANTI." },
{ S_ABOUT_PROJECT, L"Projektsida:" },
{ S_ABOUT_WEBSITE, L"Webbplats:" },
{ S_ABOUT_CONTACT, L"Kontakt:" },
{ S_CMDLINE_TITLE, L"Kommandoradsalternativ" },
{ S_CSV_HEADER, L"Profil;SSID;Säkerhet;Kryptering;Lösenord;Anslut;Gäller för;Adapter;Fil" },
{ S_CSV_NAME, L"WiFi-profiler.csv" },
{ S_CLI_NOADMIN, L"Varning: ingen administratörsbehörighet - lösenorden exporteras i krypterad form." },
{ S_CLI_UNKNOWN, L"Okänd parameter: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Wi-Fi-adaptern \"%ls\" hittades inte." },
{ S_CLI_NOPROFILES, L"Inga Wi-Fi-profiler hittades." },
{ S_CLI_NOFILES, L"Inga profilfiler (*.xml) hittades i \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (krävs administratörsbehörighet?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                       starta programmet (begär administratörsbehörighet)\n"
    L"WLANTool.exe /list                 lista sparade profiler\n"
    L"WLANTool.exe /export <mapp>        exportera alla profiler\n"
    L"WLANTool.exe /import <mapp|fil>    importera profilfiler (*.xml)\n"
    L"WLANTool.exe /delete <profil>      ta bort en profil\n"
    L"WLANTool.exe /noelevate            starta utan administratörsbehörighet\n"
    L"\n"
    L"Alternativ:\n"
    L"  /clear          exportera lösenord i klartext (key=clear, kräver administratörsbehörighet)\n"
    L"  /plainnames     filnamn utan adapternamn (Profil.xml)\n"
    L"  /subfolder      skapa en undermapp <dator>_<datum>\n"
    L"  /csv            spara även en översikt som CSV\n"
    L"  /user           importera endast för aktuell användare (user=current)\n"
    L"  /overwrite      skriv över befintliga profiler vid import\n"
    L"  /adapter:<namn> endast denna adapter (namn eller beskrivning)\n"
    L"  /lang:xx        språk (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Slutkod: 0 = OK, 1 = delvis misslyckat, 2 = fel.\n"
    L"Använd  start \"\" /wait WLANTool.exe ...  i en kommandotolk för att vänta på programmet." },
