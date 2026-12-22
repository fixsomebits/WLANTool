// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - French texts (Français), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Profils enregistrés / Exporter" },
{ S_TAB_IMPORT, L"Importer" },
{ S_LBL_ADAPTER, L"Carte Wi-Fi :" },
{ S_ADAPTER_ALL, L"Toutes les cartes" },
{ S_BTN_REFRESH, L"&Actualiser" },
{ S_CHK_SHOWKEYS, L"Afficher les mots de &passe" },
{ S_COL_PROFILE, L"Profil" },
{ S_COL_AUTH, L"Sécurité" },
{ S_COL_ENC, L"Chiffrement" },
{ S_COL_KEY, L"Mot de passe" },
{ S_COL_MODE, L"Connexion" },
{ S_COL_SCOPE, L"Valable pour" },
{ S_COL_ADAPTER, L"Carte" },
{ S_COL_FILE, L"Fichier" },
{ S_COL_STATUS, L"État" },
{ S_BTN_SELALL, L"&Tout cocher" },
{ S_BTN_SELNONE, L"Tout déc&ocher" },
{ S_BTN_DELETE, L"&Supprimer la sélection..." },
{ S_GRP_EXPORT, L"Options d'exportation" },
{ S_CHK_CLEAR, L"Exporter les mots de passe en &clair (key=clear)" },
{ S_CHK_SUBFOLDER, L"Créer un sous-dossier avec le nom de l'ordinateur et la &date" },
{ S_LBL_NAMES, L"Noms de fichier :" },
{ S_RAD_NETSH, L"comme netsh (Carte-Profil.xml)" },
{ S_RAD_PLAIN, L"nom du profil seulement (Profil.xml)" },
{ S_CHK_CSV, L"Enregistrer un &récapitulatif au format CSV" },
{ S_CHK_OPENFOLDER, L"Ouvrir le dossier cible après l'e&xportation" },
{ S_LBL_TARGETDIR, L"Dossier cible :" },
{ S_BTN_EXPORT, L"&Exporter la sélection" },
{ S_LBL_SOURCE, L"Source :" },
{ S_BTN_FOLDER, L"&Dossier..." },
{ S_BTN_FILES, L"&Fichiers..." },
{ S_BTN_RELOAD, L"&Relire" },
{ S_BTN_CLEARLIST, L"&Vider la liste" },
{ S_GRP_IMPORT, L"Options d'importation" },
{ S_LBL_SCOPE, L"Valable pour :" },
{ S_RAD_ALLUSERS, L"Tous les &utilisateurs" },
{ S_RAD_CURUSER, L"Utilisateur actuel &seulement (user=current)" },
{ S_LBL_TARGETIF, L"Carte cible :" },
{ S_CHK_OVERWRITE, L"Re&mplacer les profils existants" },
{ S_BTN_IMPORT, L"&Importer la sélection" },
{ S_KEY_ENCRYPTED, L"(chiffré)" },
{ S_MODE_AUTO, L"automatique" },
{ S_MODE_MANUAL, L"manuelle" },
{ S_SCOPE_ALL, L"Tous les utilisateurs" },
{ S_SCOPE_USER, L"Utilisateur actuel" },
{ S_SCOPE_GPO, L"Stratégie de groupe" },
{ S_AUTH_OPEN, L"Ouvert" },
{ S_ST_NEW, L"nouveau" },
{ S_ST_EXISTS, L"existe déjà" },
{ S_ST_IMPORTED, L"importé" },
{ S_ST_SKIPPED, L"ignoré (existe déjà)" },
{ S_ST_ERROR, L"Erreur : %ls" },
{ S_ST_INVALID, L"pas un fichier de profil Wi-Fi" },
{ S_ST_PARTIAL, L"importé en partie (%d cartes sur %d)" },
{ S_STATUS_ADMIN, L"Exécuté en tant qu'administrateur - les mots de passe sont lisibles en clair" },
{ S_STATUS_NOADMIN, L"Sans droits d'administrateur - mots de passe lisibles uniquement sous forme chiffrée" },
{ S_STATUS_PROFILES, L"%d profils, %d cochés" },
{ S_STATUS_FILES, L"%d fichiers, %d cochés" },
{ S_MENU_FILE, L"&Fichier" },
{ S_MENU_REFRESH, L"&Actualiser\tF5" },
{ S_MENU_EXIT, L"&Quitter" },
{ S_MENU_LANG, L"&Langue" },
{ S_MENU_LANG_AUTO, L"&Automatique (langue de Windows)" },
{ S_MENU_HELP, L"&Aide" },
{ S_MENU_CMDLINE, L"Options de la ligne de &commande..." },
{ S_MENU_PROJECT, L"&Page du projet sur GitHub" },
{ S_MENU_ABOUT, L"À pr&opos de WLANTool..." },
{ S_CTX_COPYKEY, L"Copier le mot de &passe" },
{ S_CTX_COPYSSID, L"Copier le &SSID" },
{ S_CTX_SHOWXML, L"Afficher le &XML du profil..." },
{ S_CTX_REMOVE, L"&Retirer de la liste" },
{ S_CTX_CLEARLOG, L"&Effacer le journal" },
{ S_MSG_NOWLAN, L"Aucune carte Wi-Fi n'a été trouvée (ou le service \"Configuration automatique WLAN\" n'est pas démarré)." },
{ S_MSG_WLANOPEN_FAIL, L"Impossible d'ouvrir l'API WLAN : %ls" },
{ S_MSG_NOTHING_CHECKED, L"Veuillez d'abord cocher au moins une entrée." },
{ S_MSG_NODIR, L"Veuillez indiquer un dossier cible." },
{ S_MSG_NOSOURCE, L"Veuillez indiquer un dossier source ou sélectionner des fichiers." },
{ S_MSG_CONFIRM_DELETE, L"Voulez-vous vraiment supprimer %d profil(s) Wi-Fi de cet ordinateur ?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Cette opération est irréversible - exportez d'abord les profils si vous risquez d'en avoir encore besoin." },
{ S_MSG_CLEAR_NOADMIN, L"Les mots de passe ne peuvent être lus en clair qu'avec des droits d'administrateur, et WLANTool s'exécute sans ces droits.\n"
    L"\n"
    L"Les fichiers exportés contiendront des clés chiffrées, importables uniquement sur cet ordinateur.\n"
    L"\n"
    L"Exporter quand même ?" },
{ S_MSG_CREATEDIR_FAIL, L"Impossible de créer le dossier \"%ls\" : %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool va redémarrer pour changer de langue." },
{ S_MSG_NOINTERFACE_IMPORT, L"Les profils ne peuvent être importés que si une carte Wi-Fi est présente." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls démarré (%ls)." },
{ S_LOG_ADAPTERS, L"%d carte(s) Wi-Fi et %d profil(s) trouvés." },
{ S_LOG_EXPORTED, L"Exporté : \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Erreur lors de l'exportation de \"%ls\" : %ls" },
{ S_LOG_EXPORT_DONE, L"Exportation terminée : %d profil(s) sur %d enregistré(s) dans \"%ls\"." },
{ S_LOG_CSV, L"Récapitulatif enregistré : %ls" },
{ S_LOG_IMPORTED, L"Importé : \"%ls\" sur %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Erreur lors de l'importation de \"%ls\" sur %ls : %ls" },
{ S_LOG_IMPORT_SKIP, L"Ignoré : \"%ls\" existe déjà sur %ls." },
{ S_LOG_IMPORT_DONE, L"Importation terminée : %d importé(s), %d ignoré(s), %d erreur(s)." },
{ S_LOG_DELETED, L"Supprimé : \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Erreur lors de la suppression de \"%ls\" (%ls) : %ls" },
{ S_LOG_LOADED, L"%d fichier(s) de profil lu(s) depuis \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Remarque : \"%ls\" contient une clé chiffrée - elle ne peut être importée que sur l'ordinateur d'où elle a été exportée." },
{ S_LOG_INVALID_FILE, L"Pas un profil Wi-Fi : %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Remarque : pas de droits d'administrateur - les mots de passe sont exportés sous forme chiffrée." },
{ S_LOG_PROFILE_ERR, L"Impossible de lire le profil \"%ls\" sur %ls : %ls" },
{ S_DLG_EXPORT_DIR, L"Choisir le dossier cible de l'exportation" },
{ S_DLG_IMPORT_DIR, L"Choisir un dossier contenant des profils Wi-Fi (*.xml)" },
{ S_DLG_XML_FILTER, L"Profils Wi-Fi (*.xml)" },
{ S_DLG_ALL_FILTER, L"Tous les fichiers (*.*)" },
{ S_XML_TITLE, L"XML du profil - %ls" },
{ S_ABOUT_TITLE, L"À propos de WLANTool" },
{ S_ABOUT_DESC, L"Sauvegarder, restaurer et gérer les profils Wi-Fi" },
{ S_ABOUT_LICENSE, L"Logiciel libre sous licence GNU General Public License v3.0 ou ultérieure avec des conditions supplémentaires (section 7), voir LICENSE et NOTICE.\n"
    L"Ce programme est fourni SANS AUCUNE GARANTIE." },
{ S_ABOUT_PROJECT, L"Page du projet :" },
{ S_ABOUT_WEBSITE, L"Site web :" },
{ S_ABOUT_CONTACT, L"Contact :" },
{ S_CMDLINE_TITLE, L"Options de la ligne de commande" },
{ S_CSV_HEADER, L"Profil;SSID;Sécurité;Chiffrement;Mot de passe;Connexion;Valable pour;Carte;Fichier" },
{ S_CSV_NAME, L"Profils-WiFi.csv" },
{ S_CLI_NOADMIN, L"Attention : pas de droits d'administrateur - les mots de passe sont exportés sous forme chiffrée." },
{ S_CLI_UNKNOWN, L"Paramètre inconnu : %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Carte Wi-Fi \"%ls\" introuvable." },
{ S_CLI_NOPROFILES, L"Aucun profil Wi-Fi trouvé." },
{ S_CLI_NOFILES, L"Aucun fichier de profil (*.xml) trouvé dans \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (droits d'administrateur requis ?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                           démarrer le programme (demande les droits d'administrateur)\n"
    L"WLANTool.exe /list                     lister les profils enregistrés\n"
    L"WLANTool.exe /export <dossier>         exporter tous les profils\n"
    L"WLANTool.exe /import <dossier|fichier> importer des fichiers de profil (*.xml)\n"
    L"WLANTool.exe /delete <profil>          supprimer un profil\n"
    L"WLANTool.exe /noelevate                démarrer sans droits d'administrateur\n"
    L"\n"
    L"Options :\n"
    L"  /clear          exporter les mots de passe en clair (key=clear, droits d'administrateur requis)\n"
    L"  /plainnames     noms de fichier sans nom de carte (Profil.xml)\n"
    L"  /subfolder      créer un sous-dossier <ordinateur>_<date>\n"
    L"  /csv            enregistrer aussi un récapitulatif CSV\n"
    L"  /user           importer pour l'utilisateur actuel seulement (user=current)\n"
    L"  /overwrite      remplacer les profils existants lors de l'importation\n"
    L"  /adapter:<nom>  seulement cette carte (nom ou description)\n"
    L"  /lang:xx        langue (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Code de sortie : 0 = OK, 1 = échec partiel, 2 = erreur.\n"
    L"Dans une invite de commandes, utilisez  start \"\" /wait WLANTool.exe ...  pour attendre la fin du programme." },
