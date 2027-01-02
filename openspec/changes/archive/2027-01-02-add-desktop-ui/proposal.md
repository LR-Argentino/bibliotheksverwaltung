# Proposal

## Why

Die Anwendungslogik ist vollständig, aber für das Bibliothekspersonal noch nicht bedienbar. Die Qt-Oberfläche macht alle Anwendungsfälle ohne Schulung nutzbar und fängt Eingabefehler früh ab.

**Projektplan:** Schritt 4 von 5 (Oberfläche). Eigener Feature-Branch, Merge nur per Pull Request.

## What Changes

- `MainWindow` mit Navigationsleiste und Statusleiste
- Vier Ansichten: `BookView`, `MemberView`, `LoanView`, `ReportView`
- `BookDialog` und `MemberDialog` mit Feldprüfung
- `BookTableModel`, `MemberTableModel`, `TransactionTableModel`
- Eingabehilfen, die Fehler vermeiden, sowie Meldungen am Feld und als Dialog
- Layout gemäß Mockup: https://claude.ai/artifact/6i9WyXDnb93tkhDmA58rij

**Ausdrücklich nicht enthalten:**
- Programmlogik in der Oberfläche. Sie ruft nur `LibraryService` auf.
- Neue Feldregeln, Geschäftsregeln oder Meldungstexte (Schritte 2 und 3)
- End-to-End-Tests E1–E13 (Schritt 5)
- Bedienelemente, die nur im Mockup und nicht im Konzept stehen (siehe design.md, OE-4.1)

## Capabilities

### New Capabilities
- `desktop-ui`: Hauptfenster, Ansichten, Dialoge, Tabellen, Eingabehilfen und Meldungen.

### Modified Capabilities

Keine.

## Impact

- Neue Dateien in `libs/app/src/bib/app/`, Änderungen an `libs/app/src/bib/app/main.cpp` und `libs/app/CMakeLists.txt`
- Tests in `tests/` mit Qt Test
- Setzt `add-library-services` voraus
- Keine neuen Abhängigkeiten
