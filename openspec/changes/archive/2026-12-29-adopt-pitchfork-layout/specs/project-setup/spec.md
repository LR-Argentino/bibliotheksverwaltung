# Spec Delta

## ADDED Requirements

### Requirement: Ordnerstruktur nach Pitchfork Layout
Das Repository SHALL dem Pitchfork Layout folgen: Programmteile als Submodule unter `libs/`, Tests unter `tests/`, Entwicklungsskripte unter `tools/`. Andere Ordner MUST NOT im Hauptordner liegen, außer ein Werkzeug verlangt sie.

#### Scenario: Hauptordner
- **WHEN** die von Git verwalteten Ordner im Hauptordner aufgelistet werden
- **THEN** erscheinen nur `libs/`, `tests/`, `tools/` und Ordner von Werkzeugen wie `.github/`, `.claude/`, `.idea/` und `openspec/`

### Requirement: Quellpfade nach Namespace
Header und Quellen eines Submoduls SHALL unterhalb von `include/` und `src/` im selben relativen Pfad liegen, und dieser SHALL dem Namespace entsprechen. Direkt in `include/` oder `src/` MUST NOT Quellcode liegen.

#### Scenario: Header und Quelle gehören zusammen
- **WHEN** die Klasse `bib::Book` im Submodul `core` gesucht wird
- **THEN** liegt der Header unter `libs/core/include/bib/Book.hpp`
- **AND** die Quelle unter `libs/core/src/bib/Book.cpp`

### Requirement: Ein Ordner für Build-Ergebnisse
Build-Ergebnisse SHALL nur unter `build/` liegen, und Git MUST diesen Ordner ignorieren.

#### Scenario: Status nach dem Build
- **WHEN** das Projekt nach `build/debug` konfiguriert und gebaut wird
- **THEN** zeigt `git status` keine neuen Dateien

### Requirement: Tests abschaltbar
Das Bauen der Tests SHALL sich beim Konfigurieren abschalten lassen. Ist das Projekt in ein anderes eingebettet, MUST es seine Tests von sich aus nicht bauen.

#### Scenario: Standard
- **WHEN** das Projekt ohne zusätzliche Angaben konfiguriert und gebaut wird
- **THEN** werden die Testprogramme gebaut

#### Scenario: Tests abgeschaltet
- **WHEN** die Tests beim Konfigurieren abgeschaltet sind
- **THEN** werden die App und `bib_core` gebaut
- **AND** GoogleTest wird nicht heruntergeladen und kein Testprogramm gebaut

#### Scenario: Eingebettet
- **WHEN** ein anderes CMake-Projekt dieses Projekt per `add_subdirectory` einbindet
- **THEN** werden die Tests dieses Projekts nicht gebaut

## MODIFIED Requirements

### Requirement: Testabdeckung der Programmlogik
Die Pipeline SHALL die Testabdeckung der Programmlogik messen, als Zeilenabdeckung über `libs/core/`. Sie MUST mindestens 80 % betragen.

#### Scenario: Abdeckung ausreichend
- **WHEN** die gemessene Abdeckung der Programmlogik 80 % oder mehr beträgt
- **THEN** ist die Prüfung grün

#### Scenario: Abdeckung zu niedrig
- **WHEN** die gemessene Abdeckung der Programmlogik unter 80 % liegt
- **THEN** ist die Prüfung rot
