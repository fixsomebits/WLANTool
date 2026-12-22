// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - Spanish texts (Español), included by lang.cpp
// Copyright (c) 2026 Markus Debus
//
// Missing entries fall back to English. Format strings use %ls and %d in the
// same order as the English text.

{ S_TAB_EXPORT, L"Perfiles guardados / Exportar" },
{ S_TAB_IMPORT, L"Importar" },
{ S_LBL_ADAPTER, L"Adaptador Wi-Fi:" },
{ S_ADAPTER_ALL, L"Todos los adaptadores" },
{ S_BTN_REFRESH, L"&Actualizar" },
{ S_CHK_SHOWKEYS, L"Mostrar &contraseñas" },
{ S_COL_PROFILE, L"Perfil" },
{ S_COL_AUTH, L"Seguridad" },
{ S_COL_ENC, L"Cifrado" },
{ S_COL_KEY, L"Contraseña" },
{ S_COL_MODE, L"Conexión" },
{ S_COL_SCOPE, L"Válido para" },
{ S_COL_ADAPTER, L"Adaptador" },
{ S_COL_FILE, L"Archivo" },
{ S_COL_STATUS, L"Estado" },
{ S_BTN_SELALL, L"Marcar &todo" },
{ S_BTN_SELNONE, L"&Desmarcar todo" },
{ S_BTN_DELETE, L"&Eliminar marcados..." },
{ S_GRP_EXPORT, L"Opciones de exportación" },
{ S_CHK_CLEAR, L"Exportar contraseñas en texto &sin cifrar (key=clear)" },
{ S_CHK_SUBFOLDER, L"Crear subcarpeta con nombre del equipo y &fecha" },
{ S_LBL_NAMES, L"Nombres de archivo:" },
{ S_RAD_NETSH, L"como netsh (Adaptador-Perfil.xml)" },
{ S_RAD_PLAIN, L"solo nombre del perfil (Perfil.xml)" },
{ S_CHK_CSV, L"Guardar &resumen como archivo CSV" },
{ S_CHK_OPENFOLDER, L"Abrir carpeta de destino tras la e&xportación" },
{ S_LBL_TARGETDIR, L"Carpeta de destino:" },
{ S_BTN_EXPORT, L"Exportar &marcados" },
{ S_LBL_SOURCE, L"Origen:" },
{ S_BTN_FOLDER, L"Car&peta..." },
{ S_BTN_FILES, L"&Archivos..." },
{ S_BTN_RELOAD, L"Re&leer" },
{ S_BTN_CLEARLIST, L"&Vaciar lista" },
{ S_GRP_IMPORT, L"Opciones de importación" },
{ S_LBL_SCOPE, L"Válido para:" },
{ S_RAD_ALLUSERS, L"Todos los &usuarios" },
{ S_RAD_CURUSER, L"Solo el usuario a&ctual (user=current)" },
{ S_LBL_TARGETIF, L"Adaptador de destino:" },
{ S_CHK_OVERWRITE, L"S&obrescribir perfiles existentes" },
{ S_BTN_IMPORT, L"&Importar marcados" },
{ S_KEY_ENCRYPTED, L"(cifrada)" },
{ S_MODE_AUTO, L"automática" },
{ S_MODE_MANUAL, L"manual" },
{ S_SCOPE_ALL, L"Todos los usuarios" },
{ S_SCOPE_USER, L"Usuario actual" },
{ S_SCOPE_GPO, L"Directiva de grupo" },
{ S_AUTH_OPEN, L"Abierta" },
{ S_ST_NEW, L"nuevo" },
{ S_ST_EXISTS, L"ya existe" },
{ S_ST_IMPORTED, L"importado" },
{ S_ST_SKIPPED, L"omitido (ya existe)" },
{ S_ST_ERROR, L"Error: %ls" },
{ S_ST_INVALID, L"no es un archivo de perfil Wi-Fi" },
{ S_ST_PARTIAL, L"importado en parte (%d de %d adaptadores)" },
{ S_STATUS_ADMIN, L"Ejecutando como administrador - las contraseñas se pueden leer sin cifrar" },
{ S_STATUS_NOADMIN, L"Sin derechos de administrador - las contraseñas solo se pueden leer cifradas" },
{ S_STATUS_PROFILES, L"%d perfiles, %d marcados" },
{ S_STATUS_FILES, L"%d archivos, %d marcados" },
{ S_MENU_FILE, L"&Archivo" },
{ S_MENU_REFRESH, L"&Actualizar\tF5" },
{ S_MENU_EXIT, L"&Salir" },
{ S_MENU_LANG, L"&Idioma" },
{ S_MENU_LANG_AUTO, L"&Automático (idioma de Windows)" },
{ S_MENU_HELP, L"Ay&uda" },
{ S_MENU_CMDLINE, L"Opciones de línea de &comandos..." },
{ S_MENU_PROJECT, L"&Página del proyecto en GitHub" },
{ S_MENU_ABOUT, L"Acerca &de WLANTool..." },
{ S_CTX_COPYKEY, L"Copiar &contraseña" },
{ S_CTX_COPYSSID, L"Copiar &SSID" },
{ S_CTX_SHOWXML, L"Mostrar &XML del perfil..." },
{ S_CTX_REMOVE, L"&Quitar de la lista" },
{ S_CTX_CLEARLOG, L"&Borrar registro" },
{ S_MSG_NOWLAN, L"No se ha encontrado ningún adaptador Wi-Fi (o el servicio \"Configuración automática de WLAN\" no se está ejecutando)." },
{ S_MSG_WLANOPEN_FAIL, L"No se ha podido abrir la API de WLAN: %ls" },
{ S_MSG_NOTHING_CHECKED, L"Marque primero al menos una entrada." },
{ S_MSG_NODIR, L"Indique una carpeta de destino." },
{ S_MSG_NOSOURCE, L"Indique una carpeta de origen o seleccione archivos." },
{ S_MSG_CONFIRM_DELETE, L"¿Seguro que desea eliminar %d perfil(es) Wi-Fi de este equipo?\n"
    L"\n"
    L"%ls\n"
    L"\n"
    L"Esta acción no se puede deshacer: exporte antes los perfiles si puede volver a necesitarlos." },
{ S_MSG_CLEAR_NOADMIN, L"Las contraseñas solo se pueden leer sin cifrar con derechos de administrador, y WLANTool se está ejecutando sin ellos.\n"
    L"\n"
    L"Los archivos exportados contendrán claves cifradas que solo se pueden importar en este equipo.\n"
    L"\n"
    L"¿Exportar de todos modos?" },
{ S_MSG_CREATEDIR_FAIL, L"No se ha podido crear la carpeta \"%ls\": %ls" },
{ S_MSG_LANG_RESTART, L"FixSomeBits WLANTool se reiniciará para cambiar el idioma." },
{ S_MSG_NOINTERFACE_IMPORT, L"Los perfiles solo se pueden importar si hay un adaptador Wi-Fi." },
{ S_LOG_START, L"FixSomeBits WLANTool %ls iniciado (%ls)." },
{ S_LOG_ADAPTERS, L"Se han encontrado %d adaptador(es) Wi-Fi y %d perfil(es)." },
{ S_LOG_EXPORTED, L"Exportado: \"%ls\" -> %ls%ls" },
{ S_LOG_EXPORT_ERR, L"Error al exportar \"%ls\": %ls" },
{ S_LOG_EXPORT_DONE, L"Exportación terminada: %d de %d perfil(es) guardados en \"%ls\"." },
{ S_LOG_CSV, L"Resumen guardado: %ls" },
{ S_LOG_IMPORTED, L"Importado: \"%ls\" en %ls (%ls)" },
{ S_LOG_IMPORT_ERR, L"Error al importar \"%ls\" en %ls: %ls" },
{ S_LOG_IMPORT_SKIP, L"Omitido: \"%ls\" ya existe en %ls." },
{ S_LOG_IMPORT_DONE, L"Importación terminada: %d importados, %d omitidos, %d error(es)." },
{ S_LOG_DELETED, L"Eliminado: \"%ls\" (%ls)" },
{ S_LOG_DELETE_ERR, L"Error al eliminar \"%ls\" (%ls): %ls" },
{ S_LOG_LOADED, L"%d archivo(s) de perfil leídos de \"%ls\"." },
{ S_LOG_ENCRYPTED_HINT, L"Nota: \"%ls\" contiene una clave cifrada; solo se puede importar en el equipo en el que se exportó." },
{ S_LOG_INVALID_FILE, L"No es un perfil Wi-Fi: %ls" },
{ S_LOG_NOT_ELEVATED_KEYS, L"Nota: sin derechos de administrador - las contraseñas se exportan cifradas." },
{ S_LOG_PROFILE_ERR, L"No se ha podido leer el perfil \"%ls\" en %ls: %ls" },
{ S_DLG_EXPORT_DIR, L"Seleccione la carpeta de destino para la exportación" },
{ S_DLG_IMPORT_DIR, L"Seleccione una carpeta con perfiles Wi-Fi (*.xml)" },
{ S_DLG_XML_FILTER, L"Perfiles Wi-Fi (*.xml)" },
{ S_DLG_ALL_FILTER, L"Todos los archivos (*.*)" },
{ S_XML_TITLE, L"XML del perfil - %ls" },
{ S_ABOUT_TITLE, L"Acerca de WLANTool" },
{ S_ABOUT_DESC, L"Guardar, restaurar y administrar perfiles Wi-Fi" },
{ S_ABOUT_LICENSE, L"Software libre bajo la GNU General Public License v3.0 o posterior con condiciones adicionales (sección 7), véanse LICENSE y NOTICE.\n"
    L"Este programa se ofrece SIN NINGUNA GARANTÍA." },
{ S_ABOUT_PROJECT, L"Página del proyecto:" },
{ S_ABOUT_WEBSITE, L"Sitio web:" },
{ S_ABOUT_CONTACT, L"Contacto:" },
{ S_CMDLINE_TITLE, L"Opciones de línea de comandos" },
{ S_CSV_HEADER, L"Perfil;SSID;Seguridad;Cifrado;Contraseña;Conexión;Válido para;Adaptador;Archivo" },
{ S_CSV_NAME, L"Perfiles-WiFi.csv" },
{ S_CLI_NOADMIN, L"Advertencia: sin derechos de administrador - las contraseñas se exportan cifradas." },
{ S_CLI_UNKNOWN, L"Parámetro desconocido: %ls" },
{ S_CLI_ADAPTER_NOTFOUND, L"No se ha encontrado el adaptador Wi-Fi \"%ls\"." },
{ S_CLI_NOPROFILES, L"No se han encontrado perfiles Wi-Fi." },
{ S_CLI_NOFILES, L"No se han encontrado archivos de perfil (*.xml) en \"%ls\"." },
{ S_ACCESS_DENIED_HINT, L" (¿se necesitan derechos de administrador?)" },
{ S_CMDLINE_TEXT, L"WLANTool.exe                           iniciar el programa (solicita derechos de administrador)\n"
    L"WLANTool.exe /list                     listar los perfiles guardados\n"
    L"WLANTool.exe /export <carpeta>         exportar todos los perfiles\n"
    L"WLANTool.exe /import <carpeta|archivo> importar archivos de perfil (*.xml)\n"
    L"WLANTool.exe /delete <perfil>          eliminar un perfil\n"
    L"WLANTool.exe /noelevate                iniciar sin derechos de administrador\n"
    L"\n"
    L"Opciones:\n"
    L"  /clear            exportar contraseñas sin cifrar (key=clear, requiere derechos de administrador)\n"
    L"  /plainnames       nombres de archivo sin nombre del adaptador (Perfil.xml)\n"
    L"  /subfolder        crear una subcarpeta <equipo>_<fecha>\n"
    L"  /csv              guardar además un resumen en CSV\n"
    L"  /user             importar solo para el usuario actual (user=current)\n"
    L"  /overwrite        sobrescribir perfiles existentes al importar\n"
    L"  /adapter:<nombre> solo este adaptador (nombre o descripción)\n"
    L"  /lang:xx          idioma (en, de, fr, es, it, nl, pt, pl, cs, sv, da, nb, fi)\n"
    L"\n"
    L"Código de salida: 0 = OK, 1 = error parcial, 2 = error.\n"
    L"En un símbolo del sistema, use  start \"\" /wait WLANTool.exe ...  para esperar a que termine el programa." },
