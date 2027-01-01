# Proposal

## Why

Anwendungslogik und Oberfläche brauchen eine geprüfte Grundlage: feste Datensätze, eine Eingabeprüfung mit verständlichen Meldungen und eine absturzsichere Speicherung in Binärdateien. Ohne sie lässt sich kein Anwendungsfall testen.

**Projektplan:** Schritt 2 von 5 (Datenmodell, Eingabeprüfung, Persistenz). Eigener Feature-Branch, Merge nur per Pull Request.

## What Changes

- Datensätze `Book`, `Member`, `Transaction` und Hilfstypen `BookInput`, `MemberInput`, `Result<T>`, `FieldError`, `ErrorCode`, `DailyReport`
- Umwandlung von Texten für die Suche mit utf8proc: Groß- und Kleinschreibung, „ß“ und „ss“ sowie zusammengesetzte und zerlegte Umlaute gelten als gleich
- `IdFormat` für die Anzeige und das Einlesen von Buch-ID und Ausweis-Nr.
- `Validator` mit Bereinigung, Feldregeln und den Meldungen für `InvalidInput`
- `IStorage` mit `BinaryStorage`, `BinaryReader`, `BinaryWriter`, `MemoryStorage` und einer Testvariante mit Schreibfehlern
- Meldungen für `StorageError` und `CorruptFile`
- Speicherung mit gleichem Dateiformat und gleichem Fehlerverhalten auf macOS und Windows
- Der Version-Platzhalter entfällt, weil jetzt echter Code existiert.

**Ausdrücklich nicht enthalten:**
- Geschäftsregeln und ihre Meldungen (`NotFound`, `BookNotAvailable`, `BookNotLent`, `HasOpenLoans`) sowie die Meldung zu `InternalError` → Schritt 3
- Auslösen des Speicherns nach jeder Änderung und Rücknahme im Arbeitsspeicher → Schritt 3, denn beides steuert `LibraryService`
- Dialoge, Statusleiste und Beenden des Programms bei beschädigter Datei → Schritt 4
- Umsetzung der Prüfung von Datum und Suchbegriff → Schritt 3, in `LibraryService`. Die Regeln stehen bereits hier in `input-validation`.
- Integrationstests I1–I9 → Schritt 5

## Capabilities

### New Capabilities
- `domain-model`: Datensätze, Hilfsstrukturen und ID-Format.
- `input-validation`: Bereinigung, Feldregeln und Feldmeldungen.
- `binary-storage`: Dateiformat, Laden, absturzsicheres Speichern und Speichervarianten für Tests.

### Modified Capabilities

Keine.

## Impact

- Neue Dateien in `libs/core/include/bib/`, `libs/core/src/bib/` und `tests/unit/`
- Entfernt: `Version.hpp`, `Version.cpp`, `tests/unit/VersionTest.cpp`. `libs/app/src/bib/app/main.cpp` verliert den Bezug auf `bib::version()`.
- Neue Abhängigkeit von `bib_core`: utf8proc 2.12.0 (C-Bibliothek, MIT-Lizenz), per FetchContent
