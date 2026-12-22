// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Portuguese (Portugal) texts (Português), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Perfis guardados / Exportar" },
{ S_TAB_IMPORT, L"Importar" },
{ S_LBL_ADAPTER, L"Adaptador Wi-Fi:" },
{ S_ADAPTER_ALL, L"Todos os adaptadores" },
{ S_BTN_REFRESH, L"&Atualizar" },
{ S_CHK_SHOWKEYS, L"Mostrar pala&vras-passe" },
{ S_COL_PROFILE, L"Perfil" },
{ S_COL_AUTH, L"Segurança" },
{ S_COL_ENC, L"Encriptação" },
{ S_COL_KEY, L"Palavra-passe" },
{ S_COL_MODE, L"Ligação" },
{ S_COL_SCOPE, L"Válido para" },
{ S_COL_ADAPTER, L"Adaptador" },
{ S_COL_FILE, L"Ficheiro" },
{ S_COL_STATUS, L"Estado" },
{ S_BTN_SELALL, L"Marcar &tudo" },
{ S_BTN_SELNONE, L"&Desmarcar tudo" },
{ S_BTN_DELETE, L"&Eliminar marcados..." },
{ S_GRP_EXPORT, L"Opções de exportação" },
{ S_CHK_CLEAR, L"Exportar palavras-passe em texto sim&ples (key=clear)" },
{ S_CHK_SUBFOLDER, L"Criar &subpasta com nome do computador e data" },
{ S_LBL_NAMES, L"Nomes de ficheiro:" },
{ S_RAD_NETSH, L"como o netsh (Adaptador-Perfil.xml)" },
{ S_RAD_PLAIN, L"só o nome do perfil (Perfil.xml)" },
{ S_CHK_CSV, L"Guardar &resumo como ficheiro CSV" },
{ S_CHK_OPENFOLDER, L"Abrir pasta de destino após a e&xportação" },
{ S_LBL_TARGETDIR, L"Pasta de destino:" },
{ S_BTN_EXPORT, L"Exportar &marcados" },
{ S_LBL_SOURCE, L"Origem:" },
{ S_BTN_FOLDER, L"&Pasta..." },
{ S_BTN_FILES, L"&Ficheiros..." },
{ S_BTN_RELOAD, L"&Reler" },
{ S_BTN_CLEARLIST, L"&Limpar lista" },
{ S_GRP_IMPORT, L"Opções de importação" },
{ S_LBL_SCOPE, L"Válido para:" },
{ S_RAD_ALLUSERS, L"Todos os &utilizadores" },
{ S_RAD_CURUSER, L"Só o utilizador atual (user=&current)" },
{ S_LBL_TARGETIF, L"Adaptador de destino:" },
{ S_CHK_OVERWRITE, L"Substituir perfis &existentes" },
{ S_BTN_IMPORT, L"&Importar marcados" },
{ S_KEY_ENCRYPTED, L"(encriptada)" },
{ S_MODE_AUTO, L"automática" },
{ S_MODE_MANUAL, L"manual" },
{ S_SCOPE_ALL, L"Todos os utilizadores" },
{ S_SCOPE_USER, L"Utilizador atual" },
{ S_SCOPE_GPO, L"Política de grupo" },
{ S_AUTH_OPEN, L"Aberta" },
{ S_ST_NEW, L"novo" },
{ S_ST_EXISTS, L"já existe" },
{ S_ST_IMPORTED, L"importado" },
{ S_ST_SKIPPED, L"ignorado (já existe)" },
{ S_ST_ERROR, L"Erro: %ls" },
{ S_ST_INVALID, L"não é um ficheiro de perfil Wi-Fi" },
{ S_ST_PARTIAL, L"importado em parte (%d de %d adaptadores)" },
{ S_STATUS_ADMIN, L"Em execução como administrador - as palavras-passe podem ser lidas em texto simples" },
{ S_STATUS_NOADMIN, L"Sem direitos de administrador - as palavras-passe só podem ser lidas encriptadas" },
{ S_STATUS_PROFILES, L"%d perfis, %d marcados" },
{ S_STATUS_FILES, L"%d ficheiros, %d marcados" },
{ S_MENU_FILE, L"&Ficheiro" },
{ S_MENU_REFRESH, L"&Atualizar\tF5" },
{ S_MENU_EXIT, L"&Sair" },
{ S_MENU_LANG, L"&Idioma" },
{ S_MENU_LANG_AUTO, L"&Automático (idioma do Windows)" },
{ S_MENU_HELP, L"A&juda" },
{ S_MENU_CMDLINE, L"Opções da linha de &comandos..." },
{ S_MENU_PROJECT, L"&Página do projeto no GitHub" },
{ S_MENU_ABOUT, L"&Acerca do WLANTool..." },
{ S_CTX_COPYKEY, L"Copiar &palavra-passe" },
{ S_CTX_COPYSSID, L"Copiar &SSID" },
{ S_CTX_SHOWXML, L"Mostrar &XML do perfil..." },
{ S_CTX_REMOVE, L"&Remover da lista" },
{ S_CTX_CLEARLOG, L"&Limpar registo" },
{ S_MSG_NOWLAN, L"Não foi encontrado nenhum adaptador Wi-Fi (ou o serviço \"Configuração Automática de WLAN\" não está em execução)." },
{ S_MSG_WLANOPEN_FAIL, L"Não foi possível abrir a API WLAN: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Marque primeiro pelo menos uma entrada." },
{ S_MSG_NODIR, L"Indique uma pasta de destino." },
{ S_MSG_NOSOURCE, L"Indique uma pasta de origem ou selecione ficheiros." },
{ S_MSG_CONFIRM_DELETE, L"Pretende mesmo eliminar %d perfil(is) Wi-Fi deste computador?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Esta ação não pode ser anulada - exporte primeiro os perfis se ainda puder precisar deles." },
{ S_MSG_CLEAR_NOADMIN, L"As palavras-passe só podem ser lidas em texto simples com direitos de administrador, e o WLANTool está a ser executado sem eles.\n"
    L"\n"
    L"Os ficheiros exportados terão chaves encriptadas que só podem ser importadas neste computador.\n"
    L"\n"
    L"Exportar mesmo assim?" },
{ S_MSG_CREATEDIR_FAIL, L"Não foi possível criar a pasta \"%ls\": %ls" },
{ S_MSG_LANG_RESTART, L"O FixSomeBits WLANTool vai ser reiniciado para mudar o idioma." },
{ S_MSG_NOINTERFACE_IMPORT, L"Os perfis só podem ser importados se existir um adaptador Wi-Fi." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls iniciado (%ls)." },
{ S_LOG_ADAPTERS, L"Encontrado(s) %d adaptador(es) Wi-Fi e %d perfil(is)." },
{ S_LOG_EXPORTED, L"Exportado: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Erro ao exportar \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Exportação concluída: %d de %d perfil(is) guardado(s) em \"%ls\"." },
{ S_LOG_CSV, L"Resumo guardado: %ls" },
{ S_LOG_IMPORTED, L"Importado: \"%ls\" em %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Erro ao importar \"%ls\" em %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Ignorado: \"%ls\" já existe em %ls." },
{ S_LOG_IMPORT_DONE, L"Importação concluída: %d importado(s), %d ignorado(s), %d erro(s)." },
{ S_LOG_DELETED, L"Eliminado: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Erro ao eliminar \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d ficheiro(s) de perfil lido(s) de \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Nota: \"%ls\" contém uma chave encriptada - só pode ser importado no computador onde foi exportado." },
{ S_LOG_INVALID_FILE, L"Não é um perfil Wi-Fi: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Nota: sem direitos de administrador - as palavras-passe são exportadas encriptadas." },
{ S_LOG_PROFILE_ERR, L"Não foi possível ler o perfil \"%ls\" em %ls: %ls" },
{ S_DLG_EXPORT_DIR, L"Escolha a pasta de destino da exportação" },
{ S_DLG_IMPORT_DIR, L"Escolha uma pasta com perfis Wi-Fi (*.xml)" },
{ S_DLG_XML_FILTER, L"Perfis Wi-Fi (*.xml)" },
{ S_DLG_ALL_FILTER, L"Todos os ficheiros (*.*)" },
{ S_XML_TITLE, L"XML do perfil - %ls" },
{ S_ABOUT_TITLE, L"Acerca do WLANTool" },
{ S_ABOUT_DESC, L"Guardar, restaurar e gerir perfis Wi-Fi" },
{ S_ABOUT_LICENSE, L"Software livre sob a GNU General Public License v3.0 ou posterior com condições adicionais (secção 7), ver LICENSE e NOTICE.\n"
    L"Este programa é fornecido SEM QUALQUER GARANTIA." },
{ S_ABOUT_PROJECT, L"Página do projeto:" },
{ S_ABOUT_WEBSITE, L"Sítio Web:" },
{ S_ABOUT_CONTACT, L"Contacto:" },
{ S_CMDLINE_TITLE, L"Opções da linha de comandos" },
{ S_CSV_HEADER, L"Perfil;SSID;Segurança;Encriptação;Palavra-passe;Ligação;Válido para;Adaptador;Ficheiro" },
{ S_CSV_NAME, L"Perfis-WiFi.csv" },
{ S_CLI_NOADMIN, L"Aviso: sem direitos de administrador - as palavras-passe são exportadas encriptadas." },
{ S_CLI_UNKNOWN, L"Parâmetro desconhecido: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"Adaptador Wi-Fi \"%ls\" não encontrado." },
{ S_CLI_NOPROFILES, L"Nenhum perfil Wi-Fi encontrado." },
{ S_CLI_NOFILES, L"Nenhum ficheiro de perfil (*.xml) encontrado em \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (são necessários direitos de administrador?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                          iniciar o programa (pede direitos de administrador)\n"
    L"WLANTool.exe /list                    listar os perfis guardados\n"
    L"WLANTool.exe /export <pasta>          exportar todos os perfis\n"
    L"WLANTool.exe /import <pasta|ficheiro> importar ficheiros de perfil (*.xml)\n"
    L"WLANTool.exe /delete <perfil>         eliminar um perfil\n"
    L"WLANTool.exe /noelevate               iniciar sem direitos de administrador\n"
    L"\n"
    L"Opções:\n"
    L"  /clear          exportar palavras-passe em texto simples (key=clear, requer direitos de administrador)\n"
    L"  /plainnames     nomes de ficheiro sem nome do adaptador (Perfil.xml)\n"
    L"  /subfolder      criar uma subpasta <computador>_<data>\n"
    L"  /csv            guardar também um resumo em CSV\n"
    L"  /user           importar só para o utilizador atual (user=current)\n"
    L"  /overwrite      substituir perfis existentes ao importar\n"
    L"  /adapter:<nome> só este adaptador (nome ou descrição)\n"
    L"  /lang:xx        idioma (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Código de saída: 0 = OK, 1 = falha parcial, 2 = erro.\n"
    L"Numa linha de comandos, use  start \"\" /wait WLANTool.exe ...  para esperar pelo programa." },
