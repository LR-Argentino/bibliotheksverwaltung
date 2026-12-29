# project-setup Specification

## Purpose

Stellt sicher, dass das Projekt reproduzierbar gebaut wird und jede Änderung vor dem Merge in master automatisch und vollständig geprüft ist.

## Requirements

### Requirement: Bibliothek bib_core
Das CMake-Projekt SHALL das Target `bib_core` als statische Bibliothek ohne Qt bereitstellen.

#### Scenario: bib_core ist frei von Qt
- **WHEN** `bib_core` gebaut wird
- **THEN** entsteht eine statische Bibliothek
- **AND** weder ihre Quellen noch ihre Link-Abhängigkeiten verwenden Qt

### Requirement: App-Target
Das CMake-Projekt SHALL die App als Qt-Widgets-Programm bauen, unter macOS als Bundle und unter Windows als ausführbare Datei.

#### Scenario: App unter macOS bauen
- **WHEN** das App-Target unter macOS gebaut wird
- **THEN** entsteht ein macOS-Bundle, das mit Qt Widgets und `bib_core` gelinkt ist

#### Scenario: App unter Windows bauen
- **WHEN** das App-Target unter Windows gebaut wird
- **THEN** entsteht eine `.exe`, die mit Qt Widgets und `bib_core` gelinkt ist

### Requirement: Testprogramme
Das CMake-Projekt SHALL Testprogramme mit GoogleTest und mit Qt Test bereitstellen.

#### Scenario: Tests beider Frameworks ausführen
- **WHEN** nach dem Build alle Tests gestartet werden
- **THEN** laufen die Tests mit GoogleTest und die Tests mit Qt Test

### Requirement: Auslöser der Pipeline
Die GitHub-Actions-Pipeline SHALL bei jedem Push laufen. Für Pull Requests MUST NOT ein zusätzlicher Lauf starten, dort gilt das Ergebnis des Push-Laufs zum selben Commit.

#### Scenario: Push
- **WHEN** ein Commit auf einen beliebigen Branch gepusht wird
- **THEN** startet die Pipeline

#### Scenario: Pull Request
- **WHEN** ein Pull Request für einen bereits gepushten Commit geöffnet wird
- **THEN** startet kein weiterer Lauf, und der Pull Request zeigt die Prüfungen des Push-Laufs

### Requirement: Prüfung auf macOS und Windows
Die Pipeline SHALL jede ihrer Prüfungen auf macOS und auf Windows ausführen: Debug-Build mit Sanitizern, alle Teststufen und Testabdeckung.

#### Scenario: Beide Betriebssysteme
- **WHEN** die Pipeline startet
- **THEN** laufen alle Prüfungen auf macOS und auf Windows

#### Scenario: Fehler auf nur einem Betriebssystem
- **WHEN** eine Prüfung nur auf einem der beiden Betriebssysteme fehlschlägt
- **THEN** wird die Pipeline rot
- **AND** die Prüfungen auf dem anderen Betriebssystem laufen trotzdem zu Ende

### Requirement: Debug-Build mit Sanitizern
Die Pipeline SHALL das Projekt als Debug-Build mit AddressSanitizer und UndefinedBehaviorSanitizer bauen.

#### Scenario: Speicherfehler
- **WHEN** ein Test einen ungültigen Speicherzugriff auslöst
- **THEN** meldet AddressSanitizer den Fehler und die Pipeline wird rot

#### Scenario: Undefiniertes Verhalten
- **WHEN** ein Test undefiniertes Verhalten auslöst
- **THEN** meldet UndefinedBehaviorSanitizer den Fehler und die Pipeline wird rot

### Requirement: Teststufen in der Pipeline
Die Pipeline SHALL Unit-Tests, Integrationstests und End-to-End-Tests ausführen, die End-to-End-Tests ohne Bildschirm.

#### Scenario: Alle Teststufen laufen
- **WHEN** der Build in der Pipeline erfolgreich war
- **THEN** werden Unit-Tests, Integrationstests und End-to-End-Tests ausgeführt

#### Scenario: End-to-End-Tests ohne Bildschirm
- **WHEN** die End-to-End-Tests auf dem CI-Server ohne Bildschirm starten
- **THEN** laufen sie vollständig durch

### Requirement: Testabdeckung der Programmlogik
Die Pipeline SHALL die Testabdeckung der Programmlogik messen, als Zeilenabdeckung über `libs/core/`. Sie MUST mindestens 80 % betragen.

#### Scenario: Abdeckung ausreichend
- **WHEN** die gemessene Abdeckung der Programmlogik 80 % oder mehr beträgt
- **THEN** ist die Prüfung grün

#### Scenario: Abdeckung zu niedrig
- **WHEN** die gemessene Abdeckung der Programmlogik unter 80 % liegt
- **THEN** ist die Prüfung rot

### Requirement: Merge-Sperre für master
Der Merge in `master` SHALL nur erlaubt sein, wenn alle Prüfungen der Pipeline grün sind, sonst MUST er gesperrt sein.

#### Scenario: Alles grün
- **WHEN** alle Prüfungen eines Pull Requests grün sind
- **THEN** ist der Merge in `master` erlaubt

#### Scenario: Eine Prüfung rot
- **WHEN** mindestens eine Prüfung eines Pull Requests rot ist
- **THEN** ist der Merge in `master` gesperrt

#### Scenario: Administrator
- **WHEN** ein Administrator einen Pull Request mit roter Prüfung mergen will
- **THEN** ist der Merge ebenfalls gesperrt

### Requirement: Vollständige Regressionstests
Alle Tests SHALL bei jeder Änderung vollständig laufen, damit sie als Regressionstests dienen.

#### Scenario: Kleine Änderung
- **WHEN** eine Änderung nur eine einzelne Datei betrifft
- **THEN** führt die Pipeline trotzdem alle Tests aller Teststufen aus

### Requirement: Lasttest außerhalb der CI
Der Lasttest MUST NOT in der CI laufen, weil die Laufzeiten auf CI-Servern schwanken.

#### Scenario: Pipeline ohne Lasttest
- **WHEN** die Pipeline läuft
- **THEN** wird der Lasttest nicht ausgeführt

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
