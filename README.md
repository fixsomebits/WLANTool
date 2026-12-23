# FixSomeBits WLANTool

**Back up, restore and manage the WLAN profiles of a Windows PC - with a clear user interface instead of `netsh`.**

Whenever a PC is replaced or reinstalled, its known WLANs and their passwords should move along.
With Windows' own tools this means an elevated command prompt and

```bat
netsh wlan export profile key=clear folder=C:\WLAN-Backup
```

on the old PC, and one `netsh wlan add profile` per file (or a `for` loop) on the new one:

```bat
for %f in (C:\WLAN-Backup\*.xml) do netsh wlan add profile filename="%f" user=current
```

You do not see which profiles and passwords you are saving, cannot choose single profiles conveniently
and get no overview of what worked. WLANTool does the same with a few clicks: it lists all saved
profiles with their security settings and passwords, exports any selection, imports profile files
(also from `netsh`) and deletes profiles that are no longer needed.

- Single portable `.exe` (64-bit Windows, x64 or ARM64), no installation
- Profile files are fully compatible with `netsh wlan export profile` / `netsh wlan add profile`
- User interface in 13 European languages (automatic, switchable): Čeština, Dansk, Deutsch, English,
  Español, Français, Italiano, Nederlands, Norsk, Polski, Português, Suomi, Svenska
- Command line mode for scripts and deployment
- 64-bit Windows 10 and 11 (Windows 7/8.1 should work as well, but are not tested)

![WLANTool main window](docs/screenshots/main_en.png)

*Main window with the export options. The same window with the German user interface:
[main_de.png](docs/screenshots/main_de.png).*

## Features

### Saved profiles / Export
- List of all WLAN profiles of all WLAN adapters (or of one adapter): profile name, SSID, security
  (e.g. *WPA2-Personal*, *WPA3-Personal*, *WPA2-Enterprise*), encryption, password, connection mode
  (automatic / manual), scope (all users / current user / Group Policy) and adapter
- **Show passwords** (plain text with administrator rights, see below)
- Right-click: copy password, copy SSID, show the profile XML (also by double-click)
- Sort by any column
- Export the checked profiles:
  - passwords in plain text (`key=clear`) or encrypted
  - file names like `netsh` (`<Adapter>-<Profile>.xml`, e.g. `WLAN-Office.xml`) or just `<Profile>.xml`
  - optionally into a subfolder `<COMPUTER>_<date>` - handy for customer backups
  - optionally an overview `WLAN-Profiles.csv` (`;`-separated, UTF-8, opens directly in Excel)
  - optionally open the target folder afterwards
- **Delete** the checked profiles (with confirmation)

### Import
- Read a folder (all `*.xml`), select single files or simply drag files/folders onto the window
- The list shows profile, SSID, security, password and whether the profile already exists on this PC
- Options:
  - **All users** or **current user only** (`user=current`)
  - all WLAN adapters or one specific adapter
  - overwrite existing profiles or skip them
- The result of every file is shown in the list and in the log

### Plain text passwords and administrator rights
Windows returns WLAN passwords in plain text only to administrators. Without administrator rights the
password is exported in encrypted form (`<protected>true</protected>`); such a file can only be imported
on the **same** computer. That is why WLANTool asks for administrator rights when it starts (UAC prompt).
If the prompt is declined, it runs without them and shows this in the status bar; exporting with
`key=clear` then asks whether to export with encrypted keys instead. `WLANTool.exe /noelevate` starts
it without asking. The command line mode never asks and keeps the rights of the console it runs in.

Note on *current user only*: per-user profiles are created for the account that runs WLANTool.
If a standard user enters the credentials of another administrator account for the elevation,
that would be the administrator account - import per-user profiles with `WLANTool.exe /noelevate`.

> **The exported files and the CSV overview contain the WLAN passwords in plain text.**
> Store them like any other password list.

## Command line

```
WLANTool.exe                        start the program (asks for administrator rights)
WLANTool.exe /list                  list the saved profiles
WLANTool.exe /export <folder>       export all profiles
WLANTool.exe /import <folder|file>  import profile files (*.xml)
WLANTool.exe /delete <profile>      delete a profile
WLANTool.exe /noelevate             start the program without administrator rights

Options:
  /clear          export passwords in plain text (key=clear, needs admin rights); /list: show passwords
  /plainnames     file names without adapter name (Profile.xml)
  /subfolder      create a subfolder <computer>_<date>
  /csv            additionally save an overview as CSV
  /user           import for the current user only (user=current)
  /overwrite      overwrite existing profiles when importing (default: skip)
  /adapter:<name> only this adapter (connection name such as "WLAN" or adapter description)
  /lang:xx        language (cs, da, de, en, es, fi, fr, it, nb, nl, pl, pt, sv)
```

Exit code: `0` = OK, `1` = partly failed, `2` = error.

WLANTool is a Windows (GUI) program. An interactive command prompt does not wait for it;
use `start /wait` to get the output and the exit code there. Batch files and PowerShell scripts wait:

```bat
start "" /wait WLANTool.exe /export C:\WLAN-Backup /clear /csv
echo %ERRORLEVEL%
```

```powershell
$p = Start-Process .\WLANTool.exe -ArgumentList '/import','C:\WLAN-Backup','/overwrite' -Wait -PassThru
$p.ExitCode
```

| netsh | WLANTool |
|---|---|
| `netsh wlan show profiles` | `WLANTool /list` |
| `netsh wlan export profile key=clear folder=C:\WLAN-Backup` | `WLANTool /export C:\WLAN-Backup /clear` |
| `netsh wlan add profile filename="C:\WLAN-Backup\WLAN-Name.xml" user=current` | `WLANTool /import "C:\WLAN-Backup\WLAN-Name.xml" /user` |
| `netsh wlan delete profile name="Name"` | `WLANTool /delete "Name"` |

## Settings

The options, folders and the window position are saved in `WLANTool.ini` next to the program
(if that folder is writable, otherwise in `%LOCALAPPDATA%\WLANTool`). Delete the file to reset them.

```ini
[Settings]
Language=auto        ; auto or cs, da, de, en, es, fi, fr, it, nb, nl, pl, pt, sv
ExportDir=C:\WLAN-Backup
ImportDir=C:\WLAN-Backup
```

## Building

### Visual Studio 2019/2022
```
cmake -B build -A x64        (or -A Win32 for a 32-bit build, not released)
cmake --build build --config Release
```
Or open the folder in Visual Studio ("Open a local folder") and build the CMake target.

### MinGW-w64 (Linux or MSYS2)
```
./build_mingw.sh
```
Creates `out/x64/WLANTool.exe` (statically linked). `./build_mingw.sh x86` also builds a 32-bit version in `out/x86/`.

The program uses the Windows Native Wifi API (`WlanGetProfile`, `WlanSetProfile`, `WlanDeleteProfile`),
the same interface `netsh wlan` is based on. The WLAN AutoConfig service must be running.

## License

GPL-3.0-or-later with additional terms under section 7 of the GPL:
attribution of the author (7(b)) and marking of modified versions (7(c)).
See [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE) for the exact wording.

## Disclaimer / Haftungsausschluss

**EN:** This software is provided free of charge as a private, non-commercial
project, **without any warranty**. Use it at your own risk and keep backups.
Liability is limited to intent and gross negligence as far as the law allows;
mandatory statutory liability remains unaffected. Sections 15 to 17 of the GNU GPL v3 apply in addition.

**DE:** Diese Software wird unentgeltlich als privates, nicht-kommerzielles
Projekt bereitgestellt, **ohne Gewähr** für Fehlerfreiheit, Eignung für einen
bestimmten Zweck oder ununterbrochenen Betrieb. Die Nutzung erfolgt auf eigenes
Risiko; legen Sie vor dem Einsatz Datensicherungen an. Der Autor haftet nur für
Vorsatz und grobe Fahrlässigkeit (§§ 521, 523, 524 BGB); zwingende gesetzliche
Haftung bleibt unberührt. Ergänzend gelten die Abschnitte 15 bis 17 der GNU GPL v3.

## Contact

fixsomebits is a private, non-commercial hobby project.
Website: [www.fixsomebits.net](https://www.fixsomebits.net) · E-Mail: [info@fixsomebits.net](mailto:info@fixsomebits.net)

## Changelog

See [CHANGELOG.md](CHANGELOG.md).
