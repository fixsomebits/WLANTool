// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Italian texts (Italiano), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Profili salvati / Esporta" },
{ S_TAB_IMPORT, L"Importa" },
{ S_LBL_ADAPTER, L"Scheda Wi-Fi:" },
{ S_ADAPTER_ALL, L"Tutte le schede" },
{ S_BTN_REFRESH, L"&Aggiorna" },
{ S_CHK_SHOWKEYS, L"&Mostra password" },
{ S_COL_PROFILE, L"Profilo" },
{ S_COL_AUTH, L"Sicurezza" },
{ S_COL_ENC, L"Crittografia" },
{ S_COL_KEY, L"Password" },
{ S_COL_MODE, L"Connessione" },
{ S_COL_SCOPE, L"Valido per" },
{ S_COL_ADAPTER, L"Scheda" },
{ S_COL_FILE, L"File" },
{ S_COL_STATUS, L"Stato" },
{ S_BTN_SELALL, L"Seleziona &tutto" },
{ S_BTN_SELNONE, L"&Deseleziona tutto" },
{ S_BTN_DELETE, L"&Elimina selezionati..." },
{ S_GRP_EXPORT, L"Opzioni di esportazione" },
{ S_CHK_CLEAR, L"Esporta le password in &chiaro (key=clear)" },
{ S_CHK_SUBFOLDER, L"Crea una &sottocartella con nome del computer e data" },
{ S_LBL_NAMES, L"Nomi dei file:" },
{ S_RAD_NETSH, L"come netsh (Scheda-Profilo.xml)" },
{ S_RAD_PLAIN, L"solo nome del profilo (Profilo.xml)" },
{ S_CHK_CSV, L"Salva il &riepilogo come file CSV" },
{ S_CHK_OPENFOLDER, L"Apri la cartella di destinazione dopo l'esportazi&one" },
{ S_LBL_TARGETDIR, L"Cartella di destinazione:" },
{ S_BTN_EXPORT, L"Es&porta selezionati" },
{ S_LBL_SOURCE, L"Origine:" },
{ S_BTN_FOLDER, L"&Cartella..." },
{ S_BTN_FILES, L"&File..." },
{ S_BTN_RELOAD, L"&Rileggi" },
{ S_BTN_CLEARLIST, L"S&vuota elenco" },
{ S_GRP_IMPORT, L"Opzioni di importazione" },
{ S_LBL_SCOPE, L"Valido per:" },
{ S_RAD_ALLUSERS, L"Tutti gli &utenti" },
{ S_RAD_CURUSER, L"Solo l'utente &attuale (user=current)" },
{ S_LBL_TARGETIF, L"Scheda di destinazione:" },
{ S_CHK_OVERWRITE, L"S&ovrascrivi i profili esistenti" },
{ S_BTN_IMPORT, L"&Importa selezionati" },
{ S_KEY_ENCRYPTED, L"(crittografata)" },
{ S_MODE_AUTO, L"automatica" },
{ S_MODE_MANUAL, L"manuale" },
{ S_SCOPE_ALL, L"Tutti gli utenti" },
{ S_SCOPE_USER, L"Utente attuale" },
{ S_SCOPE_GPO, L"Criteri di gruppo" },
{ S_AUTH_OPEN, L"Aperta" },
{ S_ST_NEW, L"nuovo" },
{ S_ST_EXISTS, L"già presente" },
{ S_ST_IMPORTED, L"importato" },
{ S_ST_SKIPPED, L"saltato (già presente)" },
{ S_ST_ERROR, L"Errore: %ls" },
{ S_ST_INVALID, L"non è un file di profilo Wi-Fi" },
{ S_ST_PARTIAL, L"importato in parte (%d di %d schede)" },
{ S_STATUS_ADMIN, L"In esecuzione come amministratore - le password sono leggibili in chiaro" },
{ S_STATUS_NOADMIN, L"Senza diritti di amministratore - le password sono leggibili solo in forma crittografata" },
{ S_STATUS_PROFILES, L"%d profili, %d selezionati" },
{ S_STATUS_FILES, L"%d file, %d selezionati" },
{ S_MENU_FILE, L"&File" },
{ S_MENU_REFRESH, L"&Aggiorna\tF5" },
{ S_MENU_EXIT, L"&Esci" },
{ S_MENU_LANG, L"&Lingua" },
{ S_MENU_LANG_AUTO, L"&Automatica (lingua di Windows)" },
{ S_MENU_HELP, L"&Guida" },
{ S_MENU_CMDLINE, L"Opzioni della riga di &comando..." },
{ S_MENU_PROJECT, L"&Pagina del progetto su GitHub" },
{ S_MENU_ABOUT, L"&Informazioni su WLANTool..." },
{ S_CTX_COPYKEY, L"Copia &password" },
{ S_CTX_COPYSSID, L"Copia &SSID" },
{ S_CTX_SHOWXML, L"Mostra &XML del profilo..." },
{ S_CTX_REMOVE, L"&Rimuovi dall'elenco" },
{ S_CTX_CLEARLOG, L"&Cancella registro" },
{ S_MSG_NOWLAN, L"Non è stata trovata alcuna scheda Wi-Fi (oppure il servizio \"Configurazione automatica WLAN\" non è in esecuzione)." },
{ S_MSG_WLANOPEN_FAIL, L"Impossibile aprire l'API WLAN: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Selezionare prima almeno una voce." },
{ S_MSG_NODIR, L"Indicare una cartella di destinazione." },
{ S_MSG_NOSOURCE, L"Indicare una cartella di origine o selezionare dei file." },
{ S_MSG_CONFIRM_DELETE, L"Eliminare davvero %d profilo/i Wi-Fi da questo computer?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"L'operazione non può essere annullata: esportare prima i profili se potrebbero servire ancora." },
{ S_MSG_CLEAR_NOADMIN, L"Le password possono essere lette in chiaro solo con i diritti di amministratore, ma WLANTool è in esecuzione senza.\n"
    L"\n"
    L"I file esportati conterranno chiavi crittografate, importabili solo su questo computer.\n"
    L"\n"
    L"Esportare comunque?" },
{ S_MSG_CREATEDIR_FAIL, L"Impossibile creare la cartella \"%ls\": %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool verrà riavviato per cambiare la lingua." },
{ S_MSG_NOINTERFACE_IMPORT, L"I profili possono essere importati solo se è presente una scheda Wi-Fi." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls avviato (%ls)." },
{ S_LOG_ADAPTERS, L"%d scheda/e Wi-Fi e %d profilo/i trovati." },
{ S_LOG_EXPORTED, L"Esportato: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Errore durante l'esportazione di \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Esportazione completata: %d di %d profili salvati in \"%ls\"." },
{ S_LOG_CSV, L"Riepilogo salvato: %ls" },
{ S_LOG_IMPORTED, L"Importato: \"%ls\" su %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Errore durante l'importazione di \"%ls\" su %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Saltato: \"%ls\" è già presente su %ls." },
{ S_LOG_IMPORT_DONE, L"Importazione completata: %d importati, %d saltati, %d errori." },
{ S_LOG_DELETED, L"Eliminato: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Errore durante l'eliminazione di \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d file di profilo letti da \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Nota: \"%ls\" contiene una chiave crittografata; può essere importato solo sul computer da cui è stato esportato." },
{ S_LOG_INVALID_FILE, L"Non è un profilo Wi-Fi: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Nota: nessun diritto di amministratore - le password vengono esportate in forma crittografata." },
{ S_LOG_PROFILE_ERR, L"Impossibile leggere il profilo \"%ls\" su %ls: %ls" },
{ S_DLG_EXPORT_DIR, L"Scegliere la cartella di destinazione per l'esportazione" },
{ S_DLG_IMPORT_DIR, L"Scegliere una cartella con profili Wi-Fi (*.xml)" },
{ S_DLG_XML_FILTER, L"Profili Wi-Fi (*.xml)" },
{ S_DLG_ALL_FILTER, L"Tutti i file (*.*)" },
{ S_XML_TITLE, L"XML del profilo - %ls" },
{ S_ABOUT_TITLE, L"Informazioni su WLANTool" },
{ S_ABOUT_DESC, L"Salvare, ripristinare e gestire i profili Wi-Fi" },
{ S_ABOUT_LICENSE, L"Software libero con licenza GNU General Public License v3.0 o successiva e condizioni aggiuntive (sezione 7), vedere LICENSE e NOTICE.\n"
    L"Questo programma viene fornito SENZA ALCUNA GARANZIA." },
{ S_ABOUT_PROJECT, L"Pagina del progetto:" },
{ S_ABOUT_WEBSITE, L"Sito web:" },
{ S_ABOUT_CONTACT, L"Contatto:" },
{ S_CMDLINE_TITLE, L"Opzioni della riga di comando" },
{ S_CSV_HEADER, L"Profilo;SSID;Sicurezza;Crittografia;Password;Connessione;Valido per;Scheda;File" },
{ S_CSV_NAME, L"Profili-WiFi.csv" },
{ S_CLI_NOADMIN, L"Attenzione: nessun diritto di amministratore - le password vengono esportate in forma crittografata." },
{ S_CLI_UNKNOWN, L"Parametro sconosciuto: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Scheda Wi-Fi \"%ls\" non trovata." },
{ S_CLI_NOPROFILES, L"Nessun profilo Wi-Fi trovato." },
{ S_CLI_NOFILES, L"Nessun file di profilo (*.xml) trovato in \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (servono i diritti di amministratore?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                         avvia il programma (richiede i diritti di amministratore)\n"
    L"WLANTool.exe /list                   elenca i profili salvati\n"
    L"WLANTool.exe /export <cartella>      esporta tutti i profili\n"
    L"WLANTool.exe /import <cartella|file> importa file di profilo (*.xml)\n"
    L"WLANTool.exe /delete <profilo>       elimina un profilo\n"
    L"WLANTool.exe /noelevate              avvia senza diritti di amministratore\n"
    L"\n"
    L"Opzioni:\n"
    L"  /clear          esporta le password in chiaro (key=clear, servono i diritti di amministratore)\n"
    L"  /plainnames     nomi dei file senza nome della scheda (Profilo.xml)\n"
    L"  /subfolder      crea una sottocartella <computer>_<data>\n"
    L"  /csv            salva anche un riepilogo in CSV\n"
    L"  /user           importa solo per l'utente attuale (user=current)\n"
    L"  /overwrite      sovrascrive i profili esistenti durante l'importazione\n"
    L"  /adapter:<nome> solo questa scheda (nome o descrizione)\n"
    L"  /lang:xx        lingua (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Codice di uscita: 0 = OK, 1 = parzialmente non riuscito, 2 = errore.\n"
    L"Nel prompt dei comandi usare  start \"\" /wait WLANTool.exe ...  per attendere la fine del programma." },
