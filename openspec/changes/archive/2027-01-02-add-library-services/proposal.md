# Proposal

## Why

Datensätze, Eingabeprüfung und Speicher existieren, aber noch keine Anwendungsfälle. `LibraryService` verbindet sie zu einer einzigen Schnittstelle, auf der die Oberfläche aufsetzen kann, und setzt die Geschäftsregeln durch.

**Projektplan:** Schritt 3 von 5 (Anwendungslogik). Eigener Feature-Branch, Merge nur per Pull Request.

## What Changes

- `LibraryService` mit einer Funktion je Anwendungsfall und festem Ablauf, dazu `load()`, `findBook(id)`, `findMember(id)`, `validateBook(input)` und `validateMember(input)` (OE-3.7, OE-4.2, OE-4.3)
- Geschäftsregeln mit den Fehlercodes `NotFound`, `BookNotAvailable`, `BookNotLent`, `HasOpenLoans` und ihren Meldungen, dazu die Meldung zu `InternalError`
- `BookRepository`, `MemberRepository`, `TransactionRepository`
- `ReportService` für den Tagesbericht
- `Logger` für die optionale Protokollierung
- Speichern nach jeder erfolgreichen Änderung und Rücknahme im Arbeitsspeicher, wenn es fehlschlägt

**Ausdrücklich nicht enthalten:**
- Feldregeln, Feldmeldungen und Dateiformat (Schritt 2)
- Oberfläche (Schritt 4)
- Integrations-, End-to-End- und Lasttests (Schritt 5)
- `std::map`, `std::unordered_map`, invertierter Index, Trigramm-Index und Suffix-Array (im Konzept verworfen)

## Capabilities

### New Capabilities
- `library-service`: Anwendungsfälle, Ablauf, Fehlerbehandlung und Antwortzeiten.
- `repositories`: Verwaltung und Suche der Bücher, Personen und Vorgänge.
- `report-service`: Tagesbericht.
- `logging`: optionale Protokollierung von Suche, Tagesbericht, Laden und Speichern.

### Modified Capabilities
- `input-validation`: Geschäftsregeln und ihre Meldungen kommen hinzu. Bestehende Requirements bleiben unverändert.
- `domain-model`: Im Suchschlüssel einer Person trennt ein Leerzeichen Vor- und Nachname, damit die Suche den vollen Namen findet (OE-3.12).

## Impact

- Neue Dateien in `libs/core/include/bib/`, `libs/core/src/bib/` und `tests/`
- Setzt `add-domain-validation-storage` voraus
- Keine neuen Abhängigkeiten
