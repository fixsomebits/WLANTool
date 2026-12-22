// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Finnish texts (Suomi), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Tallennetut profiilit / Vienti" },
{ S_TAB_IMPORT, L"Tuonti" },
{ S_LBL_ADAPTER, L"Wi-Fi-sovitin:" },
{ S_ADAPTER_ALL, L"Kaikki sovittimet" },
{ S_BTN_REFRESH, L"&Päivitä" },
{ S_CHK_SHOWKEYS, L"Näytä &salasanat" },
{ S_COL_PROFILE, L"Profiili" },
{ S_COL_AUTH, L"Suojaus" },
{ S_COL_ENC, L"Salaus" },
{ S_COL_KEY, L"Salasana" },
{ S_COL_MODE, L"Yhdistä" },
{ S_COL_SCOPE, L"Koskee" },
{ S_COL_ADAPTER, L"Sovitin" },
{ S_COL_FILE, L"Tiedosto" },
{ S_COL_STATUS, L"Tila" },
{ S_BTN_SELALL, L"Valitse &kaikki" },
{ S_BTN_SELNONE, L"Poista &valinnat" },
{ S_BTN_DELETE, L"Po&ista valitut..." },
{ S_GRP_EXPORT, L"Vientiasetukset" },
{ S_CHK_CLEAR, L"Vie salasanat selväkielisi&nä (key=clear)" },
{ S_CHK_SUBFOLDER, L"Luo &alikansio, jossa tietokoneen nimi ja päivämäärä" },
{ S_LBL_NAMES, L"Tiedostonimet:" },
{ S_RAD_NETSH, L"kuten netsh (Sovitin-Profiili.xml)" },
{ S_RAD_PLAIN, L"vain profiilin nimi (Profiili.xml)" },
{ S_CHK_CSV, L"Tallenna &yhteenveto CSV-tiedostona" },
{ S_CHK_OPENFOLDER, L"Avaa kohdekansio viennin &jälkeen" },
{ S_LBL_TARGETDIR, L"Kohdekansio:" },
{ S_BTN_EXPORT, L"Vi&e valitut" },
{ S_LBL_SOURCE, L"Lähde:" },
{ S_BTN_FOLDER, L"Ka&nsio..." },
{ S_BTN_FILES, L"Tie&dostot..." },
{ S_BTN_RELOAD, L"&Lue uudelleen" },
{ S_BTN_CLEARLIST, L"Tyhjennä l&uettelo" },
{ S_GRP_IMPORT, L"Tuontiasetukset" },
{ S_LBL_SCOPE, L"Koskee:" },
{ S_RAD_ALLUSERS, L"Kaikki käytt&äjät" },
{ S_RAD_CURUSER, L"Vain nykyinen käyttäjä (user=&current)" },
{ S_LBL_TARGETIF, L"Kohdesovitin:" },
{ S_CHK_OVERWRITE, L"Korvaa &olemassa olevat profiilit" },
{ S_BTN_IMPORT, L"&Tuo valitut" },
{ S_KEY_ENCRYPTED, L"(salattu)" },
{ S_MODE_AUTO, L"automaattinen" },
{ S_MODE_MANUAL, L"manuaalinen" },
{ S_SCOPE_ALL, L"Kaikki käyttäjät" },
{ S_SCOPE_USER, L"Nykyinen käyttäjä" },
{ S_SCOPE_GPO, L"Ryhmäkäytäntö" },
{ S_AUTH_OPEN, L"Avoin" },
{ S_ST_NEW, L"uusi" },
{ S_ST_EXISTS, L"on jo olemassa" },
{ S_ST_IMPORTED, L"tuotu" },
{ S_ST_SKIPPED, L"ohitettu (on jo olemassa)" },
{ S_ST_ERROR, L"Virhe: %ls" },
{ S_ST_INVALID, L"ei Wi-Fi-profiilitiedosto" },
{ S_ST_PARTIAL, L"tuotu osittain (%d/%d sovittimeen)" },
{ S_STATUS_ADMIN, L"Suoritetaan järjestelmänvalvojana - salasanat voidaan lukea selväkielisinä" },
{ S_STATUS_NOADMIN, L"Ilman järjestelmänvalvojan oikeuksia - salasanat voidaan lukea vain salattuina" },
{ S_STATUS_PROFILES, L"Profiileja: %d, valittu: %d" },
{ S_STATUS_FILES, L"Tiedostoja: %d, valittu: %d" },
{ S_MENU_FILE, L"&Tiedosto" },
{ S_MENU_REFRESH, L"&Päivitä\tF5" },
{ S_MENU_EXIT, L"&Lopeta" },
{ S_MENU_LANG, L"&Kieli" },
{ S_MENU_LANG_AUTO, L"&Automaattinen (Windowsin kieli)" },
{ S_MENU_HELP, L"&Ohje" },
{ S_MENU_CMDLINE, L"&Komentorivin parametrit..." },
{ S_MENU_PROJECT, L"&Projektisivu GitHubissa" },
{ S_MENU_ABOUT, L"&Tietoja WLANToolista..." },
{ S_CTX_COPYKEY, L"Kopioi sa&lasana" },
{ S_CTX_COPYSSID, L"Kopioi &SSID" },
{ S_CTX_SHOWXML, L"Näytä profiilin &XML..." },
{ S_CTX_REMOVE, L"&Poista luettelosta" },
{ S_CTX_CLEARLOG, L"&Tyhjennä loki" },
{ S_MSG_NOWLAN, L"Wi-Fi-sovitinta ei löytynyt (tai WLAN AutoConfig -palvelu ei ole käynnissä)." },
{ S_MSG_WLANOPEN_FAIL, L"WLAN-ohjelmointirajapintaa ei voitu avata: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Valitse ensin vähintään yksi kohde." },
{ S_MSG_NODIR, L"Anna kohdekansio." },
{ S_MSG_NOSOURCE, L"Anna lähdekansio tai valitse tiedostot." },
{ S_MSG_CONFIRM_DELETE, L"Haluatko varmasti poistaa tästä tietokoneesta %d Wi-Fi-profiilia?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Toimintoa ei voi kumota - vie profiilit ensin, jos saatat tarvita niitä vielä." },
{ S_MSG_CLEAR_NOADMIN, L"Salasanat voidaan lukea selväkielisinä vain järjestelmänvalvojan oikeuksilla, ja WLANTool on käynnissä ilman niitä.\n"
    L"\n"
    L"Viedyt tiedostot sisältävät salattuja avaimia, jotka voidaan tuoda vain tähän tietokoneeseen.\n"
    L"\n"
    L"Viedäänkö silti?" },
{ S_MSG_CREATEDIR_FAIL, L"Kansiota \"%ls\" ei voitu luoda: %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool käynnistetään uudelleen kielen vaihtamiseksi." },
{ S_MSG_NOINTERFACE_IMPORT, L"Profiileja voi tuoda vain, jos Wi-Fi-sovitin on käytettävissä." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls käynnistetty (%ls)." },
{ S_LOG_ADAPTERS, L"Löytyi %d Wi-Fi-sovitinta ja %d profiilia." },
{ S_LOG_EXPORTED, L"Viety: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Virhe vietäessä \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Vienti valmis: %d/%d profiilia tallennettu kansioon \"%ls\"." },
{ S_LOG_CSV, L"Yhteenveto tallennettu: %ls" },
{ S_LOG_IMPORTED, L"Tuotu: \"%ls\" sovittimeen %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Virhe tuotaessa \"%ls\" sovittimeen %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Ohitettu: \"%ls\" on jo olemassa sovittimessa %ls." },
{ S_LOG_IMPORT_DONE, L"Tuonti valmis: %d tuotu, %d ohitettu, %d virhettä." },
{ S_LOG_DELETED, L"Poistettu: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Virhe poistettaessa \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d profiilitiedostoa luettu kansiosta \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Huomautus: \"%ls\" sisältää salatun avaimen - sen voi tuoda vain tietokoneeseen, josta se vietiin." },
{ S_LOG_INVALID_FILE, L"Ei Wi-Fi-profiili: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Huomautus: ei järjestelmänvalvojan oikeuksia - salasanat viedään salattuina." },
{ S_LOG_PROFILE_ERR, L"Profiilia \"%ls\" sovittimessa %ls ei voitu lukea: %ls" },
{ S_DLG_EXPORT_DIR, L"Valitse vientikohteen kansio" },
{ S_DLG_IMPORT_DIR, L"Valitse kansio, jossa on Wi-Fi-profiileja (*.xml)" },
{ S_DLG_XML_FILTER, L"Wi-Fi-profiilit (*.xml)" },
{ S_DLG_ALL_FILTER, L"Kaikki tiedostot (*.*)" },
{ S_XML_TITLE, L"Profiilin XML - %ls" },
{ S_ABOUT_TITLE, L"Tietoja WLANToolista" },
{ S_ABOUT_DESC, L"Wi-Fi-profiilien varmuuskopiointi, palautus ja hallinta" },
{ S_ABOUT_LICENSE, L"Vapaa ohjelmisto GNU General Public License v3.0 -lisenssin tai sitä uudemman version alaisena lisäehdoin (kohta 7), katso LICENSE ja NOTICE.\n"
    L"Tälle ohjelmalle EI MYÖNNETÄ MINKÄÄNLAISTA TAKUUTA." },
{ S_ABOUT_PROJECT, L"Projektisivu:" },
{ S_ABOUT_WEBSITE, L"Verkkosivusto:" },
{ S_ABOUT_CONTACT, L"Yhteystiedot:" },
{ S_CMDLINE_TITLE, L"Komentorivin parametrit" },
{ S_CSV_HEADER, L"Profiili;SSID;Suojaus;Salaus;Salasana;Yhdistä;Koskee;Sovitin;Tiedosto" },
{ S_CSV_NAME, L"WiFi-profiilit.csv" },
{ S_CLI_NOADMIN, L"Varoitus: ei järjestelmänvalvojan oikeuksia - salasanat viedään salattuina." },
{ S_CLI_UNKNOWN, L"Tuntematon parametri: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Wi-Fi-sovitinta \"%ls\" ei löytynyt." },
{ S_CLI_NOPROFILES, L"Wi-Fi-profiileja ei löytynyt." },
{ S_CLI_NOFILES, L"Kansiosta \"%ls\" ei löytynyt profiilitiedostoja (*.xml)." },
{ S_ACCESS_DENIED_HINT, L" (tarvitaanko järjestelmänvalvojan oikeudet?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                           käynnistä ohjelma (pyytää järjestelmänvalvojan oikeuksia)\n"
    L"WLANTool.exe /list                     luettele tallennetut profiilit\n"
    L"WLANTool.exe /export <kansio>          vie kaikki profiilit\n"
    L"WLANTool.exe /import <kansio|tiedosto> tuo profiilitiedostot (*.xml)\n"
    L"WLANTool.exe /delete <profiili>        poista profiili\n"
    L"WLANTool.exe /noelevate                käynnistä ilman järjestelmänvalvojan oikeuksia\n"
    L"\n"
    L"Asetukset:\n"
    L"  /clear          vie salasanat selväkielisinä (key=clear, vaatii järjestelmänvalvojan oikeudet)\n"
    L"  /plainnames     tiedostonimet ilman sovittimen nimeä (Profiili.xml)\n"
    L"  /subfolder      luo alikansio <tietokone>_<päivämäärä>\n"
    L"  /csv            tallenna lisäksi yhteenveto CSV-muodossa\n"
    L"  /user           tuo vain nykyiselle käyttäjälle (user=current)\n"
    L"  /overwrite      korvaa olemassa olevat profiilit tuonnissa\n"
    L"  /adapter:<nimi> vain tämä sovitin (nimi tai kuvaus)\n"
    L"  /lang:xx        kieli (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Paluukoodi: 0 = OK, 1 = osittain epäonnistui, 2 = virhe.\n"
    L"Käytä komentokehotteessa  start \"\" /wait WLANTool.exe ...  odottaaksesi ohjelman päättymistä." },
