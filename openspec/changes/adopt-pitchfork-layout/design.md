# Design

## Context

Motivation: siehe proposal.md, „Why“. Die Trennung in `bib_core` (ohne Qt) und App ist eine feste Vorgabe der Architektur. `bib_core`, `bibliotheksverwaltung`, `core_tests` und `e2e_tests` heißen in CMake unabhängig vom Ordner, deshalb bleiben die Verweise zwischen den Targets gültig.

Pfade mit Ordnernamen stehen an diesen Stellen: `add_subdirectory` in der obersten `CMakeLists.txt`, Quellenlisten in `core/` und `app/`, Pfad zu `libbib_core.a` in `coverage.sh`, Aufruf des Skripts in `ci.yml`.

Ziel:

```
libs/
  core/   CMakeLists.txt, include/bib/*.hpp, src/bib/*.cpp
  app/    CMakeLists.txt, src/bib/app/main.cpp
tests/    unit/, e2e/ (unverändert)
tools/    coverage.sh
build/    debug/, debug-sanitizer/, … (nicht in Git)
```

## Goals / Non-Goals

**Goals:** Nach jedem Task lässt sich das Projekt bauen und alle Tests bestehen. Die Historie der Dateien bleibt nachvollziehbar.

**Non-Goals:** Installierbare Bibliothek, CMake-Presets, weitere Aufteilung von `bib_core`.

## Decisions

**Submodule unter `libs/` statt eines gemeinsamen `src/`** (PFL 4.3). PFL verlangt je Quellbaum genau eine Bibliothek (PFL 6), und die Trennung von Qt bleibt schon am Ordner sichtbar. Alternative: ein `src/` mit Unterordnern. PFL empfiehlt das für die meisten Projekte, weil Submodule Aufwand bedeuten. Verworfen, weil es hier bereits zwei Targets mit eigener `CMakeLists.txt` gibt.

**Getrennte Header und Quellen** (PFL 3.1.1) wie bisher. Neu ist nur der gleiche relative Pfad auf beiden Seiten. `bib_core` erhält zusätzlich `src/` als privaten Include-Ordner, damit private Header möglich sind, ohne nach außen sichtbar zu sein.

**`main.cpp` unter `src/bib/app/`.** PFL 3.3 erlaubt keine Quellen direkt in `src/`. Die späteren Fensterklassen liegen damit im Namespace `bib::app` und lassen sich von den Klassen aus `bib_core` unterscheiden. `main()` selbst bleibt ohne Namespace, C++ verlangt das.

**Tests bleiben in `tests/`** (PFL 3.2.2). Alternative: `Book.test.cpp` neben `Book.cpp`, von PFL empfohlen, aber nicht verlangt. Verworfen, weil die Aufteilung nach Teststufen zu den CTest-Labels passt.

**Option `BIB_BUILD_TESTS`**, Standardwert `PROJECT_IS_TOP_LEVEL`. So sind die Tests im eigenen Build an und beim Einbetten aus. Alternative: `BUILD_TESTING` aus dem CTest-Modul. Verworfen, weil dieser Name von allen eingebundenen Projekten geteilt wird.

**Verschieben mit `git mv`, getrennt von inhaltlichen Änderungen.** Git speichert Umbenennungen nicht, sondern erkennt sie an ähnlichem Inhalt. Bei unveränderten Dateien funktioniert das sicher. Nötige Anpassungen in CMake gehören in denselben Commit, damit jeder Stand baut.

**Keine neuen Unit-Tests.** Das Verhalten ändert sich nicht, die vorhandenen Tests sichern den Umbau ab. Struktur und Option werden mit den Befehlen in tasks.md geprüft.

**Datenstrukturen und Algorithmen:** keine betroffen.

## Risks / Trade-offs

- [Offene Branches mit Änderungen in `core/` führen zu Konflikten] → Umbau erst beginnen, wenn kein Branch mit nicht gemergter Arbeit offen ist, danach neue Branches von `master` anlegen.
- [Die Abdeckungsmessung findet die Bibliothek nicht mehr] → der Pfad in `coverage.sh` wird im selben Task angepasst wie die Verschiebung von `core/`.
- [Die Pflichtprüfungen in GitHub hängen an den Job-Namen `macos-latest` und `windows-latest`] → Job-Namen bleiben unverändert, nur ein Schrittname ändert sich.
- [CLion legt weiter `cmake-build-*` an] → Build-Ordner in den CMake-Profilen einstellen. Der Eintrag in `.gitignore` bleibt als Absicherung.

## Offene Entscheidungen

Stand 29.12.2026: Alle Entscheidungen sind bestätigt. Leitlinie: dem Pitchfork Layout folgen.

| Nr. | Frage | Entscheidung |
|---|---|---|
| OE-L.1 | Submodule oder ein gemeinsames `src/`? | `libs/core` und `libs/app` |
| OE-L.2 | Wo liegt `main.cpp`, und welchen Namespace erhalten die Fensterklassen? | `libs/app/src/bib/app/`, Namespace `bib::app` (PFL 3.3) |
| OE-L.3 | Tests neben den Quellen oder in `tests/`? | `tests/` wie bisher (PFL 3.2.2) |
| OE-L.4 | Option zum Abschalten der Tests, obwohl die App kaum eingebettet wird? | Ja, PFL 2.4 verlangt sie, und es ist wenig Aufwand |
