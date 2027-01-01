# library-service Specification

## Purpose

Bündelt alle Anwendungsfälle der Bibliothek in einer Schnittstelle, die Eingaben prüft, Regeln durchsetzt, speichert und immer ein Ergebnis liefert.

## Requirements

### Requirement: Bücher verwalten
`LibraryService` SHALL `addBook(input)`, `updateBook(id, input)` und `deleteBook(id)` anbieten.

#### Scenario: Buch anlegen, ändern und löschen
- **WHEN** ein gültiges Buch angelegt, geändert und gelöscht wird
- **THEN** ist jedes Ergebnis `Ok` und der Bestand zeigt jeweils den neuen Stand

#### Scenario: Ausgeliehenes Buch löschen
- **WHEN** ein ausgeliehenes Buch gelöscht wird
- **THEN** ist das Ergebnis `BookNotAvailable` und das Buch bleibt

### Requirement: Ausleihende verwalten
`LibraryService` SHALL `addMember(input)`, `updateMember(id, input)` und `deleteMember(id)` anbieten.

#### Scenario: Person anlegen, ändern und löschen
- **WHEN** eine gültige Person angelegt, geändert und gelöscht wird
- **THEN** ist jedes Ergebnis `Ok` und der Bestand zeigt jeweils den neuen Stand

#### Scenario: Person mit offener Ausleihe löschen
- **WHEN** eine Person mit offener Ausleihe gelöscht wird
- **THEN** ist das Ergebnis `HasOpenLoans` und die Person bleibt

### Requirement: Ausleihe buchen
`LibraryService` SHALL mit `lendBook(memberId, bookId)` ein Buch an eine Person ausleihen.

#### Scenario: Verfügbares Buch ausleihen
- **WHEN** ein verfügbares Buch ausgeliehen wird
- **THEN** ist das Ergebnis `Ok`, der Status `Lent`, `borrowerId` gesetzt und es gibt einen neuen Vorgang

#### Scenario: Verliehenes Buch ausleihen
- **WHEN** ein verliehenes Buch ausgeliehen wird
- **THEN** ist das Ergebnis `BookNotAvailable` und nichts ist verändert

#### Scenario: Unbekannte ID bei der Ausleihe
- **WHEN** die Buch-ID oder die Ausweis-Nr. unbekannt ist
- **THEN** ist das Ergebnis `NotFound`

### Requirement: Rückgabe buchen
`LibraryService` SHALL mit `returnBook(bookId)` die Rückgabe eines Buchs buchen.

#### Scenario: Ausgeliehenes Buch zurückgeben
- **WHEN** ein ausgeliehenes Buch zurückgegeben wird
- **THEN** ist das Ergebnis `Ok`, der Status `Available`, `borrowerId` 0 und es gibt einen neuen Vorgang

#### Scenario: Nicht verliehenes Buch zurückgeben
- **WHEN** ein nicht verliehenes Buch zurückgegeben wird
- **THEN** ist das Ergebnis `BookNotLent`

### Requirement: Suche anbieten
`LibraryService` SHALL `searchBooks(query, status)` und `searchMembers(query)` anbieten. `status` ist ein `std::optional<BookStatus>`, ohne Wert gilt kein Statusfilter.

#### Scenario: Bücher und Personen suchen
- **WHEN** ein Suchbegriff für Bücher oder Personen übergeben wird
- **THEN** enthält das Ergebnis die passenden Datensätze

### Requirement: Auskünfte anbieten
`LibraryService` SHALL `loansOfMember(memberId)`, `lendDate(bookId)`, `dailyReport(date)` und `lastSaved()` anbieten.

#### Scenario: Ausleihen einer Person und Ausleihdatum
- **WHEN** eine Person zwei Bücher ausgeliehen hat
- **THEN** liefert `loansOfMember` beide Bücher und `lendDate` je Buch den Zeitpunkt der Ausleihe

#### Scenario: Bericht und Speicherzeitpunkt
- **WHEN** eine Ausleihe gebucht wurde
- **THEN** enthält `dailyReport` für diesen Tag den Vorgang und `lastSaved` liefert den Zeitpunkt des Speicherns

#### Scenario: Speicherzeitpunkt nach einem Neustart
- **WHEN** vorhandene Dateien geladen wurden und noch nichts gespeichert ist
- **THEN** liefert `lastSaved` die jüngste Änderungszeit der Dateien

### Requirement: Bestand laden
`LibraryService` SHALL mit `load()` den gesamten Bestand laden und das Ergebnis als `Result` liefern.

#### Scenario: Beschädigte Datei beim Laden
- **WHEN** eine Datei beschädigt ist
- **THEN** liefert `load()` `CorruptFile` mit der Meldung zur betroffenen Datei

### Requirement: Einzelne Datensätze abfragen
`LibraryService` SHALL mit `findBook(id)` und `findMember(id)` einen einzelnen Datensatz zur ID liefern.

#### Scenario: Datensatz zur ID
- **WHEN** eine vorhandene bzw. eine unbekannte ID abgefragt wird
- **THEN** ist das Ergebnis der Datensatz bzw. `NotFound`

### Requirement: Eingaben vorab prüfen
`LibraryService` SHALL mit `validateBook(input)` und `validateMember(input)` Eingaben prüfen, ohne etwas zu ändern oder zu speichern.

#### Scenario: Prüfung ohne Änderung
- **WHEN** eine fehlerhafte Eingabe vorab geprüft wird
- **THEN** ist das Ergebnis `InvalidInput` mit allen Feldfehlern und der Bestand unverändert

### Requirement: Ablauf jedes Anwendungsfalls
Jeder Anwendungsfall SHALL in dieser Reihenfolge ablaufen: Validator prüft, Geschäftsregeln prüfen, Repository ändern, speichern, `Result` liefern. Nach jeder erfolgreichen Änderung MUST der betroffene Datenspeicher sofort in seine Datei geschrieben werden.

#### Scenario: Ungültige Eingabe
- **WHEN** der Validator einen Fehler findet
- **THEN** endet der Anwendungsfall mit `InvalidInput`, ohne etwas zu ändern oder zu speichern

#### Scenario: Sofortiges Speichern
- **WHEN** ein Buch erfolgreich angelegt wurde
- **THEN** ist der Bücherbestand gespeichert, bevor das Ergebnis geliefert wird

### Requirement: Rücknahme bei Speicherfehler
Schlägt das Speichern fehl, SHALL das Ergebnis `StorageError` sein und die Änderung im Arbeitsspeicher zurückgenommen werden. Speicher und Dateien MUST gleich bleiben.

#### Scenario: Ausleihe mit Speicherfehler
- **WHEN** bei einer Ausleihe das Speichern fehlschlägt (fehlerhafte `IStorage`)
- **THEN** ist das Ergebnis `StorageError`, Status und Vorgänge sind wie vorher

#### Scenario: Zweite Datei scheitert
- **WHEN** bei einer Ausleihe `buecher.dat` gespeichert wird und `vorgaenge.dat` scheitert
- **THEN** wird `buecher.dat` mit dem alten Stand erneut geschrieben und das Ergebnis ist `StorageError`

### Requirement: Unerwartete Ausnahmen
`LibraryService` SHALL unerwartete Ausnahmen abfangen und in `InternalError` umwandeln. Kein Fehler MUST zum Absturz führen.

#### Scenario: Ausnahme im Anwendungsfall
- **WHEN** während eines Anwendungsfalls eine unerwartete Ausnahme auftritt
- **THEN** ist das Ergebnis `InternalError`, die Daten sind unverändert und das Programm läuft weiter

### Requirement: Vorgänge bleiben erhalten
Abgeschlossene Vorgänge SHALL erhalten bleiben, damit der Tagesbericht vollständig bleibt.

#### Scenario: Person nach der Rückgabe gelöscht
- **WHEN** eine Person nach der Rückgabe aller Bücher gelöscht wird
- **THEN** sind ihre Vorgänge weiterhin vorhanden

### Requirement: Antwortzeiten
Die Antwortzeiten SHALL auch bei einigen tausend Büchern unter 1 s bleiben.

#### Scenario: Großer Bestand
- **WHEN** der Bestand einige tausend Bücher enthält und ein Anwendungsfall ausgeführt wird
- **THEN** liegt das Ergebnis in unter 1 s vor

### Requirement: Unit-Tests der Anwendungslogik
Die Unit-Tests SHALL isoliert mit `MemoryStorage` laufen und nach Arrange–Act–Assert aufgebaut sein. Testfälle entstehen aus Äquivalenzklassen und Grenzwertanalyse. Für jeden `ErrorCode` MUST es mindestens einen Test geben, der ihn auslöst.

#### Scenario: Jeder Fehlercode ist getestet
- **WHEN** die Unit-Tests durchgesehen werden
- **THEN** gibt es zu jedem Wert von `ErrorCode` mindestens einen Test, der ihn auslöst
