# OptimizingDuck Legacy (Windows XP, Vista, 7)

Eine native 32-Bit-Ausgabe von OptimizingDuck für ältere Windows-Versionen, auf denen .NET 10 und WPF nicht laufen. Sie ist in C++17 mit der reinen Win32-API geschrieben, kommt als einzelne EXE ohne Laufzeitumgebung und braucht keine Installation.

> **Wichtig:** Windows XP, Vista und 7 erhalten seit Jahren keine Sicherheitsupdates mehr. Diese Ausgabe macht alte Systeme schneller und ruhiger, aber nicht sicher. Bitte nicht ungeschützt mit dem Internet verbinden.

## Funktionen

- 20 Tweaks für Explorer, Leistung, Datenschutz und Dienste, jeweils nur auf den Windows-Versionen angezeigt, für die sie gelten.
- Liste mit Status (angewendet oder nicht), Risiko und vorhandener Sicherung.
- Optionaler Systemwiederherstellungspunkt vor dem Anwenden.
- Rückgängig machen: Vor jeder Änderung wird der alte Wert unter `%ProgramData%\OptimizingDuck\Legacy\backup.ini` gesichert (unter XP: `All Users\Anwendungsdaten`).
- Oberfläche auf Englisch, Deutsch, Russisch, Spanisch, Chinesisch und Japanisch, je nach Sprache von Windows.
- Läuft auf 32- und 64-Bit-Windows. Unter 64-Bit schreibt sie in die echte Registry-Ansicht, nicht nach `WOW6432Node`.

## Unterstützte Systeme

| System | Mindestversion |
| --- | --- |
| Windows XP | SP2, besser SP3 (auch XP x64 und Server 2003) |
| Windows Vista | jede Version |
| Windows 7 | jede Version |

Ab Windows 8 bitte die normale OptimizingDuck-App verwenden; die Legacy-Ausgabe beendet sich dort mit einem Hinweis. Administratorrechte sind nötig.

## Bauen

Unter Linux mit MinGW-w64 (wie in der CI):

```sh
sudo apt-get install g++-mingw-w64-i686 binutils-mingw-w64-i686 make
cd OptimizingDuck.Legacy
make
./check-imports.sh
```

Unter Windows in einer MSYS2-Shell „MINGW32“: `make CROSS=`.

Das Ergebnis liegt in `build/OptimizingDuckLegacy.exe`.

`check-imports.sh` prüft, ob die EXE nur Windows-Funktionen importiert, die in `xp-imports.txt` stehen. Eine einzige fehlende Funktion verhindert unter XP den Programmstart. Deshalb gilt: Wenn eine neue Funktion dazukommt, zuerst prüfen, ob es sie unter Windows XP gibt, und erst dann die Liste erweitern. `src/compat.cpp` ersetzt `GetThreadId` (erst ab Vista vorhanden). Diese Funktion zieht die statische libgcc von GCC 13 mit hinein.

## English summary

A native 32-bit C++/Win32 edition of OptimizingDuck for Windows XP SP2+, Vista and 7, where the .NET 10 app cannot run. It is a single portable exe that requires administrator rights. It offers 20 version-aware tweaks with a backup and undo stored in `backup.ini` and an optional System Restore point, and it is localized into six languages. Build it with `make` using MinGW-w64 (`i686-w64-mingw32-`), then run `./check-imports.sh` to make sure every import exists on Windows XP. These operating systems are out of support; the tool does not make them secure.
