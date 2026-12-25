# Design

## Context

Motivation: siehe proposal.md, „Why“. Stand im Repo:

- Root-`CMakeLists.txt`: `cmake_minimum_required(VERSION 4.0)`, C++20 ohne Compiler-Erweiterungen, `enable_testing()`, Unterordner `core`, `app`, `tests`.
- `core/`: Target `bib_core` (STATIC), öffentliche Header in `core/include/bib/`, Quellen in `core/src/`, Namespace `bib`.
- `app/`: Target `bibliotheksverwaltung`, Qt6 Widgets, `MACOSX_BUNDLE ON`.
- `tests/`: Target `core_tests` mit GoogleTest v1.18.0 (FetchContent) und `gtest_discover_tests`.
- `tests/VersionTest.h` ist eine leere, von CLion erzeugte Klasse und wird nirgends eingebunden.
- `master` ist auf GitHub noch nicht geschützt. Das Repository ist öffentlich.

## Goals / Non-Goals

**Goals:** Eine Pipeline, die lokal mit denselben CMake-Schritten nachvollziehbar ist und ab dem ersten Produktivcode greift.

**Non-Goals:** Paketierung, Release-Builds in der CI, Prüfung auf weiteren Betriebssystemen.

## Decisions

**Namenskonventionen übernehmen.** Dateien in PascalCase (`Version.hpp`, `Version.cpp`), Tests als `<Name>Test.cpp`, Header flach unter `bib/`, Testprogramme mit der Endung `_tests`. Neue Testprogramme heißen `integration_tests` und `e2e_tests`. Alternative: ein einziges Testprogramm. Verworfen, weil GoogleTest und Qt Test verschiedene Einstiegspunkte haben und die Pipeline die Stufen getrennt ausführt.

**Teststufen über CTest-Labels trennen** (`unit`, `integration`, `e2e`). So startet die Pipeline jede Stufe einzeln, lokal genügt ein `ctest`. Alternative: Filter über Testnamen. Verworfen, weil fehleranfällig bei Umbenennungen.

**Sanitizer über eine CMake-Option**, die Compile- und Link-Flags gemeinsam setzt. Lokal bleibt sie abschaltbar. Alternative: Flags nur im Workflow. Verworfen, weil CI-Fehler dann lokal schwer nachzustellen sind.

**End-to-End-Tests ohne Bildschirm** über Qts Plattform `offscreen`. Alternative: virtueller Bildschirmserver. Verworfen, weil dafür ein weiteres Werkzeug nötig wäre.

**Lasttest** wird nicht als CTest-Test der drei Stufen registriert. Die Pipeline kann ihn dadurch nicht versehentlich starten.

## Risks / Trade-offs

- [`cmake_minimum_required` 4.0 ist neuer als manche vorinstallierte CMake-Version auf CI-Servern] → Version im Workflow ausgeben und bei Bedarf CMake dort installieren.
- [Sanitizer melden Funde innerhalb von Qt] → zuerst prüfen, ob der eigene Code die Ursache ist. Ausnahmen nur gezielt und begründet.
- [Die Stufen Integration und End-to-End sind in diesem Schritt fast leer, die Pipeline ist also trivial grün] → rote Fälle einmal bewusst auslösen (siehe tasks.md).

## Offene Entscheidungen

Stand 25.12.2026: Alle Empfehlungen sind bestätigt.

| Nr. | Frage | Entscheidung |
|---|---|---|
| OE-1.1 | Auf welchem Betriebssystem läuft die CI (macOS oder Ubuntu), und wie kommt Qt dorthin? | macOS mit Homebrew-Qt, weil es der Entwicklungsumgebung entspricht |
| OE-1.2 | Womit wird die Abdeckung gemessen? Das Konzept nennt kein Werkzeug. | `llvm-cov`, gehört zur Clang-Toolchain, also kein Zusatzwerkzeug |
| OE-1.3 | Worauf beziehen sich die 80 %: Zeilen oder Zweige, und was zählt als „Programmlogik“? | Zeilenabdeckung über `core/` |
| OE-1.4 | Gilt die Merge-Sperre auch für dich als Administrator, und braucht ein Pull Request eine Freigabe? | Gilt auch für Administratoren, keine Freigabe nötig (eigene Pull Requests lassen sich nicht selbst freigeben) |
| OE-1.5 | Was prüft das Qt-Test-Programm, solange es keine Oberfläche gibt? | Ein Platzhaltertest wie `VersionTest`, der ein leeres Fenster öffnet. Er entfällt in Schritt 4. |
