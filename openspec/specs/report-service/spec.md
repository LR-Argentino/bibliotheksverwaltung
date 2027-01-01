# report-service Specification

## Purpose

Fasst die Ausleihen und Rückgaben eines Tages zu einem Bericht zusammen, der auch nach dem Löschen von Büchern und Personen lesbar bleibt.

## Requirements

### Requirement: Tagesbericht erstellen
`ReportService` SHALL mit `createDailyReport(date)` die Anzahl der Ausleihen, die Anzahl der Rückgaben und die Liste der Vorgänge des Tages liefern.

#### Scenario: Tag mit Vorgängen
- **WHEN** an einem Tag 3 Ausleihen und 2 Rückgaben gebucht wurden
- **THEN** nennt der Bericht die Anzahlen 3 und 2 und enthält fünf Vorgänge

#### Scenario: Buch nach der Rückgabe gelöscht
- **WHEN** ein Buch nach der Rückgabe gelöscht und der Bericht des Tages erstellt wird
- **THEN** zeigt der Vorgang weiterhin Titel und Name
