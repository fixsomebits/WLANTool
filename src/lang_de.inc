// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - German texts (Deutsch), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Gespeicherte Profile / Export" },
{ S_TAB_IMPORT, L"Import" },
{ S_LBL_ADAPTER, L"WLAN-Adapter:" },
{ S_ADAPTER_ALL, L"Alle Adapter" },
{ S_BTN_REFRESH, L"&Aktualisieren" },
{ S_CHK_SHOWKEYS, L"Kennwörter an&zeigen" },
{ S_COL_PROFILE, L"Profil" },
{ S_COL_SSID, L"SSID" },
{ S_COL_AUTH, L"Sicherheit" },
{ S_COL_ENC, L"Verschlüsselung" },
{ S_COL_KEY, L"Kennwort" },
{ S_COL_MODE, L"Verbinden" },
{ S_COL_SCOPE, L"Gültig für" },
{ S_COL_ADAPTER, L"Adapter" },
{ S_COL_FILE, L"Datei" },
{ S_COL_STATUS, L"Status" },
{ S_BTN_SELALL, L"Alle &markieren" },
{ S_BTN_SELNONE, L"&Keine markieren" },
{ S_BTN_DELETE, L"Markierte &löschen..." },
{ S_GRP_EXPORT, L"Exportoptionen" },
{ S_CHK_CLEAR, L"Kennwörter im Kla&rtext exportieren (key=clear)" },
{ S_CHK_SUBFOLDER, L"&Unterordner mit Computername und Datum anlegen" },
{ S_LBL_NAMES, L"Dateinamen:" },
{ S_RAD_NETSH, L"wie netsh (Adapter-Profil.xml)" },
{ S_RAD_PLAIN, L"nur Profilname (Profil.xml)" },
{ S_CHK_CSV, L"Ü&bersicht als CSV-Datei speichern" },
{ S_CHK_OPENFOLDER, L"Ziel&ordner nach dem Export öffnen" },
{ S_LBL_TARGETDIR, L"Zielordner:" },
{ S_BTN_EXPORT, L"Markierte &exportieren" },
{ S_LBL_SOURCE, L"Quelle:" },
{ S_BTN_FOLDER, L"&Ordner..." },
{ S_BTN_FILES, L"&Dateien..." },
{ S_BTN_RELOAD, L"&Neu einlesen" },
{ S_BTN_CLEARLIST, L"Liste l&eeren" },
{ S_GRP_IMPORT, L"Importoptionen" },
{ S_LBL_SCOPE, L"Gültig für:" },
{ S_RAD_ALLUSERS, L"Alle &Benutzer" },
{ S_RAD_CURUSER, L"Nur aktueller Benutzer (user=&current)" },
{ S_LBL_TARGETIF, L"Zieladapter:" },
{ S_CHK_OVERWRITE, L"Vorhandene Profile übe&rschreiben" },
{ S_BTN_IMPORT, L"Markierte &importieren" },
{ S_KEY_ENCRYPTED, L"(verschlüsselt)" },
{ S_KEY_8021X, L"(802.1X)" },
{ S_KEY_OPEN, L"-" },
{ S_MODE_AUTO, L"automatisch" },
{ S_MODE_MANUAL, L"manuell" },
{ S_SCOPE_ALL, L"Alle Benutzer" },
{ S_SCOPE_USER, L"Benutzer" },
{ S_SCOPE_GPO, L"Gruppenrichtlinie" },
{ S_AUTH_OPEN, L"Offen" },
{ S_ST_NEW, L"neu" },
{ S_ST_EXISTS, L"bereits vorhanden" },
{ S_ST_IMPORTED, L"importiert" },
{ S_ST_SKIPPED, L"übersprungen (vorhanden)" },
{ S_ST_ERROR, L"Fehler: %ls" },
{ S_ST_INVALID, L"keine WLAN-Profildatei" },
{ S_ST_PARTIAL, L"teilweise importiert (%d von %d Adaptern)" },
{ S_STATUS_ADMIN, L"Läuft als Administrator - Kennwörter können im Klartext gelesen werden" },
{ S_STATUS_NOADMIN, L"Ohne Administratorrechte - Kennwörter nur verschlüsselt lesbar" },
{ S_STATUS_PROFILES, L"%d Profile, %d markiert" },
{ S_STATUS_FILES, L"%d Dateien, %d markiert" },
{ S_MENU_FILE, L"&Datei" },
{ S_MENU_REFRESH, L"&Aktualisieren\tF5" },
{ S_MENU_EXIT, L"&Beenden" },
{ S_MENU_LANG, L"&Sprache" },
{ S_MENU_LANG_AUTO, L"&Automatisch (Windows-Sprache)" },
{ S_MENU_HELP, L"&Hilfe" },
{ S_MENU_CMDLINE, L"&Befehlszeilenparameter..." },
{ S_MENU_PROJECT, L"&Projektseite auf GitHub" },
{ S_MENU_ABOUT, L"&Info über WLANTool..." },
{ S_CTX_COPYKEY, L"&Kennwort kopieren" },
{ S_CTX_COPYSSID, L"&SSID kopieren" },
{ S_CTX_SHOWXML, L"Profil-&XML anzeigen..." },
{ S_CTX_REMOVE, L"Aus Liste &entfernen" },
{ S_CTX_CLEARLOG, L"Protokoll &leeren" },
{ S_MSG_NOWLAN, L"Es wurde kein WLAN-Adapter gefunden (oder der Dienst \"WLAN-AutoKonfig\" läuft nicht)." },
{ S_MSG_WLANOPEN_FAIL, L"Die WLAN-API konnte nicht geöffnet werden: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Bitte zuerst mindestens einen Eintrag markieren." },
{ S_MSG_NODIR, L"Bitte einen Zielordner angeben." },
{ S_MSG_NOSOURCE, L"Bitte einen Quellordner angeben oder Dateien auswählen." },
{ S_MSG_CONFIRM_DELETE, L"Sollen %d WLAN-Profil(e) wirklich von diesem Computer gelöscht werden?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Das kann nicht rückgängig gemacht werden - exportieren Sie die Profile vorher, falls Sie sie noch benötigen." },
{ S_MSG_CLEAR_NOADMIN, L"Kennwörter können nur mit Administratorrechten im Klartext ausgelesen werden, WLANTool läuft aber ohne diese Rechte.\n"
    L"\n"
    L"Die exportierten Dateien enthalten dann verschlüsselte Schlüssel, die sich nur auf diesem Computer wieder importieren lassen.\n"
    L"\n"
    L"Trotzdem exportieren?" },
{ S_MSG_CREATEDIR_FAIL, L"Der Ordner \"%ls\" konnte nicht angelegt werden: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool wird zum Umstellen der Sprache neu gestartet." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profile können nur importiert werden, wenn ein WLAN-Adapter vorhanden ist." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls gestartet (%ls)." },
{ S_LOG_ADAPTERS, L"%d WLAN-Adapter und %d Profil(e) gefunden." },
{ S_LOG_EXPORTED, L"Exportiert: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Fehler beim Export von \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Export abgeschlossen: %d von %d Profil(en) in \"%ls\" gespeichert." },
{ S_LOG_CSV, L"Übersicht gespeichert: %ls" },
{ S_LOG_IMPORTED, L"Importiert: \"%ls\" auf %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Fehler beim Import von \"%ls\" auf %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Übersprungen: \"%ls\" ist auf %ls bereits vorhanden." },
{ S_LOG_IMPORT_DONE, L"Import abgeschlossen: %d importiert, %d übersprungen, %d Fehler." },
{ S_LOG_DELETED, L"Gelöscht: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Fehler beim Löschen von \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d Profildatei(en) aus \"%ls\" eingelesen." },
{ S_LOG_ENCRYPTED_HINT, L"Hinweis: \"%ls\" enthält einen verschlüsselten Schlüssel - der Import klappt nur auf dem Computer, auf dem exportiert wurde." },
{ S_LOG_INVALID_FILE, L"Keine WLAN-Profildatei: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Hinweis: keine Administratorrechte - die Kennwörter werden verschlüsselt exportiert." },
{ S_LOG_PROFILE_ERR, L"Profil \"%ls\" auf %ls konnte nicht gelesen werden: %ls" },
{ S_DLG_EXPORT_DIR, L"Zielordner für den Export wählen" },
{ S_DLG_IMPORT_DIR, L"Ordner mit WLAN-Profilen (*.xml) wählen" },
{ S_DLG_XML_FILTER, L"WLAN-Profile (*.xml)" },
{ S_DLG_ALL_FILTER, L"Alle Dateien (*.*)" },
{ S_XML_TITLE, L"Profil-XML - %ls" },
{ S_ABOUT_TITLE, L"Info über WLANTool" },
{ S_ABOUT_DESC, L"WLAN-Profile sichern, wiederherstellen und verwalten" },
{ S_ABOUT_LICENSE, L"Freie Software unter der GNU General Public License v3.0 oder neuer mit Zusatzbedingungen (Abschnitt 7), siehe LICENSE und NOTICE.\n"
    L"Dieses Programm wird OHNE JEDE GEWÄHR bereitgestellt." },
{ S_ABOUT_PROJECT, L"Projektseite:" },
{ S_ABOUT_WEBSITE, L"Website:" },
{ S_ABOUT_CONTACT, L"Kontakt:" },
{ S_CMDLINE_TITLE, L"Befehlszeilenparameter" },
{ S_CSV_HEADER, L"Profil;SSID;Sicherheit;Verschlüsselung;Kennwort;Verbinden;Gültig für;Adapter;Datei" },
{ S_CSV_NAME, L"WLAN-Profile.csv" },
{ S_CLI_NOADMIN, L"Warnung: keine Administratorrechte - Kennwörter werden verschlüsselt exportiert." },
{ S_CLI_UNKNOWN, L"Unbekannter Parameter: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"WLAN-Adapter \"%ls\" nicht gefunden." },
{ S_CLI_NOPROFILES, L"Keine WLAN-Profile gefunden." },
{ S_CLI_NOFILES, L"Keine Profildateien (*.xml) in \"%ls\" gefunden." },
{ S_ACCESS_DENIED_HINT, L" (Administratorrechte erforderlich?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                        Programm starten (fordert Administratorrechte an)\n"
    L"WLANTool.exe /list                  gespeicherte Profile auflisten\n"
    L"WLANTool.exe /export <Ordner>       alle Profile exportieren\n"
    L"WLANTool.exe /import <Ordner|Datei> Profildateien (*.xml) importieren\n"
    L"WLANTool.exe /delete <Profil>       ein Profil löschen\n"
    L"WLANTool.exe /noelevate             ohne Administratorrechte starten\n"
    L"\n"
    L"Optionen:\n"
    L"  /clear          Kennwörter im Klartext exportieren (key=clear, Adminrechte nötig)\n"
    L"  /plainnames     Dateinamen ohne Adaptername (Profil.xml)\n"
    L"  /subfolder      Unterordner <Computer>_<Datum> anlegen\n"
    L"  /csv            zusätzlich Übersicht als CSV speichern\n"
    L"  /user           nur für den aktuellen Benutzer importieren (user=current)\n"
    L"  /overwrite      vorhandene Profile beim Import überschreiben\n"
    L"  /adapter:<Name> nur dieser Adapter (Name oder Beschreibung)\n"
    L"  /lang:xx        Sprache (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Exitcode: 0 = OK, 1 = teilweise fehlgeschlagen, 2 = Fehler.\n"
    L"In der Eingabeaufforderung mit  start \"\" /wait WLANTool.exe ...  aufrufen, damit gewartet wird." },
