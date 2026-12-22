// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Polish texts (Polski), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Zapisane profile / Eksport" },
{ S_TAB_IMPORT, L"Import" },
{ S_LBL_ADAPTER, L"Karta Wi-Fi:" },
{ S_ADAPTER_ALL, L"Wszystkie karty" },
{ S_BTN_REFRESH, L"&Odśwież" },
{ S_CHK_SHOWKEYS, L"Pokaż &hasła" },
{ S_COL_PROFILE, L"Profil" },
{ S_COL_AUTH, L"Zabezpieczenia" },
{ S_COL_ENC, L"Szyfrowanie" },
{ S_COL_KEY, L"Hasło" },
{ S_COL_MODE, L"Łączenie" },
{ S_COL_SCOPE, L"Dotyczy" },
{ S_COL_ADAPTER, L"Karta" },
{ S_COL_FILE, L"Plik" },
{ S_COL_STATUS, L"Stan" },
{ S_BTN_SELALL, L"Zaznacz &wszystkie" },
{ S_BTN_SELNONE, L"O&dznacz wszystkie" },
{ S_BTN_DELETE, L"&Usuń zaznaczone..." },
{ S_GRP_EXPORT, L"Opcje eksportu" },
{ S_CHK_CLEAR, L"Eksportuj hasła jako &zwykły tekst (key=clear)" },
{ S_CHK_SUBFOLDER, L"Utwórz &podfolder z nazwą komputera i datą" },
{ S_LBL_NAMES, L"Nazwy plików:" },
{ S_RAD_NETSH, L"jak netsh (Karta-Profil.xml)" },
{ S_RAD_PLAIN, L"tylko nazwa profilu (Profil.xml)" },
{ S_CHK_CSV, L"Zapisz zestawienie jako plik &CSV" },
{ S_CHK_OPENFOLDER, L"Po eksporcie o&twórz folder docelowy" },
{ S_LBL_TARGETDIR, L"Folder docelowy:" },
{ S_BTN_EXPORT, L"&Eksportuj zaznaczone" },
{ S_LBL_SOURCE, L"Źródło:" },
{ S_BTN_FOLDER, L"&Folder..." },
{ S_BTN_FILES, L"Pli&ki..." },
{ S_BTN_RELOAD, L"Wczytaj &ponownie" },
{ S_BTN_CLEARLIST, L"Wy&czyść listę" },
{ S_GRP_IMPORT, L"Opcje importu" },
{ S_LBL_SCOPE, L"Dotyczy:" },
{ S_RAD_ALLUSERS, L"Wszyscy &użytkownicy" },
{ S_RAD_CURUSER, L"Tylko &bieżący użytkownik (user=current)" },
{ S_LBL_TARGETIF, L"Karta docelowa:" },
{ S_CHK_OVERWRITE, L"Za&stąp istniejące profile" },
{ S_BTN_IMPORT, L"&Importuj zaznaczone" },
{ S_KEY_ENCRYPTED, L"(zaszyfrowane)" },
{ S_MODE_AUTO, L"automatycznie" },
{ S_MODE_MANUAL, L"ręcznie" },
{ S_SCOPE_ALL, L"Wszyscy użytkownicy" },
{ S_SCOPE_USER, L"Bieżący użytkownik" },
{ S_SCOPE_GPO, L"Zasady grupy" },
{ S_AUTH_OPEN, L"Otwarte" },
{ S_ST_NEW, L"nowy" },
{ S_ST_EXISTS, L"już istnieje" },
{ S_ST_IMPORTED, L"zaimportowano" },
{ S_ST_SKIPPED, L"pominięto (już istnieje)" },
{ S_ST_ERROR, L"Błąd: %ls" },
{ S_ST_INVALID, L"to nie jest plik profilu Wi-Fi" },
{ S_ST_PARTIAL, L"zaimportowano częściowo (%d z %d kart)" },
{ S_STATUS_ADMIN, L"Uruchomiono jako administrator - hasła można odczytać jako zwykły tekst" },
{ S_STATUS_NOADMIN, L"Bez uprawnień administratora - hasła można odczytać tylko w postaci zaszyfrowanej" },
{ S_STATUS_PROFILES, L"Profile: %d, zaznaczone: %d" },
{ S_STATUS_FILES, L"Pliki: %d, zaznaczone: %d" },
{ S_MENU_FILE, L"&Plik" },
{ S_MENU_REFRESH, L"&Odśwież\tF5" },
{ S_MENU_EXIT, L"&Zakończ" },
{ S_MENU_LANG, L"&Język" },
{ S_MENU_LANG_AUTO, L"&Automatycznie (język systemu Windows)" },
{ S_MENU_HELP, L"Pomo&c" },
{ S_MENU_CMDLINE, L"Opcje &wiersza polecenia..." },
{ S_MENU_PROJECT, L"Strona &projektu w serwisie GitHub" },
{ S_MENU_ABOUT, L"&Informacje o WLANTool..." },
{ S_CTX_COPYKEY, L"Kopiuj &hasło" },
{ S_CTX_COPYSSID, L"Kopiuj &SSID" },
{ S_CTX_SHOWXML, L"Pokaż &XML profilu..." },
{ S_CTX_REMOVE, L"&Usuń z listy" },
{ S_CTX_CLEARLOG, L"&Wyczyść dziennik" },
{ S_MSG_NOWLAN, L"Nie znaleziono karty Wi-Fi (lub usługa \"Autokonfiguracja sieci WLAN\" nie jest uruchomiona)." },
{ S_MSG_WLANOPEN_FAIL, L"Nie można otworzyć interfejsu WLAN API: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Najpierw zaznacz co najmniej jeden wpis." },
{ S_MSG_NODIR, L"Podaj folder docelowy." },
{ S_MSG_NOSOURCE, L"Podaj folder źródłowy lub wybierz pliki." },
{ S_MSG_CONFIRM_DELETE, L"Czy na pewno usunąć z tego komputera profile Wi-Fi (liczba: %d)?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Tej operacji nie można cofnąć - najpierw wyeksportuj profile, jeśli mogą być jeszcze potrzebne." },
{ S_MSG_CLEAR_NOADMIN, L"Hasła można odczytać jako zwykły tekst tylko z uprawnieniami administratora, a WLANTool działa bez nich.\n"
    L"\n"
    L"Wyeksportowane pliki będą zawierać zaszyfrowane klucze, które można zaimportować tylko na tym komputerze.\n"
    L"\n"
    L"Czy mimo to eksportować?" },
{ S_MSG_CREATEDIR_FAIL, L"Nie można utworzyć folderu \"%ls\": %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool zostanie uruchomiony ponownie, aby zmienić język." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profile można importować tylko wtedy, gdy jest dostępna karta Wi-Fi." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls uruchomiony (%ls)." },
{ S_LOG_ADAPTERS, L"Znalezione karty Wi-Fi: %d, profile: %d." },
{ S_LOG_EXPORTED, L"Wyeksportowano: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Błąd eksportu \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Eksport zakończony: zapisano %d z %d profili w \"%ls\"." },
{ S_LOG_CSV, L"Zapisano zestawienie: %ls" },
{ S_LOG_IMPORTED, L"Zaimportowano: \"%ls\" na %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Błąd importu \"%ls\" na %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Pominięto: \"%ls\" już istnieje na %ls." },
{ S_LOG_IMPORT_DONE, L"Import zakończony: zaimportowano %d, pominięto %d, błędy: %d." },
{ S_LOG_DELETED, L"Usunięto: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Błąd usuwania \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"Wczytano pliki profili: %d z \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Uwaga: \"%ls\" zawiera zaszyfrowany klucz - import jest możliwy tylko na komputerze, z którego go wyeksportowano." },
{ S_LOG_INVALID_FILE, L"To nie jest profil Wi-Fi: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Uwaga: brak uprawnień administratora - hasła zostaną wyeksportowane w postaci zaszyfrowanej." },
{ S_LOG_PROFILE_ERR, L"Nie można odczytać profilu \"%ls\" na %ls: %ls" },
{ S_DLG_EXPORT_DIR, L"Wybierz folder docelowy eksportu" },
{ S_DLG_IMPORT_DIR, L"Wybierz folder z profilami Wi-Fi (*.xml)" },
{ S_DLG_XML_FILTER, L"Profile Wi-Fi (*.xml)" },
{ S_DLG_ALL_FILTER, L"Wszystkie pliki (*.*)" },
{ S_XML_TITLE, L"XML profilu - %ls" },
{ S_ABOUT_TITLE, L"Informacje o WLANTool" },
{ S_ABOUT_DESC, L"Kopia zapasowa, przywracanie i zarządzanie profilami Wi-Fi" },
{ S_ABOUT_LICENSE, L"Wolne oprogramowanie na licencji GNU General Public License v3.0 lub nowszej z dodatkowymi warunkami (sekcja 7), zob. LICENSE i NOTICE.\n"
    L"Ten program jest udostępniany BEZ JAKIEJKOLWIEK GWARANCJI." },
{ S_ABOUT_PROJECT, L"Strona projektu:" },
{ S_ABOUT_WEBSITE, L"Strona internetowa:" },
{ S_ABOUT_CONTACT, L"Kontakt:" },
{ S_CMDLINE_TITLE, L"Opcje wiersza polecenia" },
{ S_CSV_HEADER, L"Profil;SSID;Zabezpieczenia;Szyfrowanie;Hasło;Łączenie;Dotyczy;Karta;Plik" },
{ S_CSV_NAME, L"Profile-WiFi.csv" },
{ S_CLI_NOADMIN, L"Ostrzeżenie: brak uprawnień administratora - hasła zostaną wyeksportowane w postaci zaszyfrowanej." },
{ S_CLI_UNKNOWN, L"Nieznany parametr: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Nie znaleziono karty Wi-Fi \"%ls\"." },
{ S_CLI_NOPROFILES, L"Nie znaleziono profili Wi-Fi." },
{ S_CLI_NOFILES, L"Nie znaleziono plików profili (*.xml) w \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (wymagane uprawnienia administratora?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                       uruchom program (prosi o uprawnienia administratora)\n"
    L"WLANTool.exe /list                 wyświetl zapisane profile\n"
    L"WLANTool.exe /export <folder>      eksportuj wszystkie profile\n"
    L"WLANTool.exe /import <folder|plik> importuj pliki profili (*.xml)\n"
    L"WLANTool.exe /delete <profil>      usuń profil\n"
    L"WLANTool.exe /noelevate            uruchom bez uprawnień administratora\n"
    L"\n"
    L"Opcje:\n"
    L"  /clear           eksportuj hasła jako zwykły tekst (key=clear, wymaga uprawnień administratora)\n"
    L"  /plainnames      nazwy plików bez nazwy karty (Profil.xml)\n"
    L"  /subfolder       utwórz podfolder <komputer>_<data>\n"
    L"  /csv             dodatkowo zapisz zestawienie w CSV\n"
    L"  /user            importuj tylko dla bieżącego użytkownika (user=current)\n"
    L"  /overwrite       zastępuj istniejące profile przy imporcie\n"
    L"  /adapter:<nazwa> tylko ta karta (nazwa lub opis)\n"
    L"  /lang:xx         język (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Kod wyjścia: 0 = OK, 1 = częściowo nieudane, 2 = błąd.\n"
    L"W wierszu polecenia użyj  start \"\" /wait WLANTool.exe ...  aby zaczekać na zakończenie programu." },
