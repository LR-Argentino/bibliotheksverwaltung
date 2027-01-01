# Spec Delta

## ADDED Requirements

### Requirement: Buch und Person müssen existieren
`LibraryService` SHALL bei Ausleihe, Rückgabe, Bearbeiten und Löschen prüfen, ob Buch und Person existieren, und sonst `NotFound` liefern.

#### Scenario: Unbekannte Buch-ID
- **WHEN** zur Buch-ID „B-09999“ kein Buch existiert
- **THEN** ist das Ergebnis `NotFound` mit der Dialogmeldung „Zur Buch-ID ‚B-09999‘ existiert kein Buch. Bitte die Eingabe prüfen.“

#### Scenario: Unbekannte Ausweis-Nr.
- **WHEN** zur Ausweis-Nr. „A-0017“ keine Person existiert
- **THEN** ist das Ergebnis `NotFound` mit der Dialogmeldung „Zur Ausweis-Nr. ‚A-0017‘ existiert keine ausleihende Person. Bitte die Eingabe prüfen.“

#### Scenario: Bearbeiten und Löschen
- **WHEN** ein nicht vorhandenes Buch oder eine nicht vorhandene Person bearbeitet oder gelöscht wird
- **THEN** ist das Ergebnis jeweils `NotFound`

### Requirement: Nur verfügbare Bücher ausleihen
`LibraryService` SHALL bei der Ausleihe prüfen, ob das Buch verfügbar ist, und sonst `BookNotAvailable` liefern.

#### Scenario: Buch bereits verliehen
- **WHEN** „Der Process“ (B-01042) seit 07.12.2026 an Lena Hoffmann (A-0042) ausgeliehen ist und erneut ausgeliehen wird
- **THEN** ist das Ergebnis `BookNotAvailable` mit der Dialogmeldung „‚Der Process‘ (B-01042) ist bereits ausgeliehen: an Lena Hoffmann (A-0042) seit 07.12.2026.“

### Requirement: Nur ausgeliehene Bücher zurückgeben
`LibraryService` SHALL bei der Rückgabe prüfen, ob das Buch ausgeliehen ist, und sonst `BookNotLent` liefern.

#### Scenario: Buch nicht ausgeliehen
- **WHEN** das verfügbare Buch „Das Schloss“ zurückgegeben wird
- **THEN** ist das Ergebnis `BookNotLent` mit der Dialogmeldung „‚Das Schloss‘ ist nicht ausgeliehen und kann nicht zurückgegeben werden.“

### Requirement: Ausgeliehene Bücher nicht löschen
`LibraryService` SHALL das Löschen eines ausgeliehenen Buchs mit `BookNotAvailable` ablehnen.

#### Scenario: Löschen eines ausgeliehenen Buchs
- **WHEN** das ausgeliehene Buch „Der Process“ gelöscht wird
- **THEN** ist das Ergebnis `BookNotAvailable` mit der Dialogmeldung „‚Der Process‘ ist ausgeliehen und kann erst nach der Rückgabe gelöscht werden.“

### Requirement: Personen mit offenen Ausleihen nicht löschen
`LibraryService` SHALL beim Löschen einer Person prüfen, ob sie offene Ausleihen hat, und dann `HasOpenLoans` liefern.

#### Scenario: Meldung mit Anzahl der Bücher
- **WHEN** Lena Hoffmann (A-0042) mit 3 ausgeliehenen Büchern gelöscht wird
- **THEN** ist das Ergebnis `HasOpenLoans` mit der Dialogmeldung „Lena Hoffmann (A-0042) hat noch 3 ausgeliehene Bücher. Bitte zuerst die Rückgabe buchen.“

#### Scenario: Meldung bei genau einem Buch
- **WHEN** Lena Hoffmann (A-0042) mit einem ausgeliehenen Buch gelöscht wird
- **THEN** lautet die Dialogmeldung „Lena Hoffmann (A-0042) hat noch 1 ausgeliehenes Buch. Bitte zuerst die Rückgabe buchen.“

### Requirement: Mehrere Exemplare
Beim Anlegen eines Buchs SHALL eine bereits vorhandene ISBN erlaubt sein. Jedes Exemplar erhält eine eigene Buch-ID.

#### Scenario: Gleiche ISBN zweimal anlegen
- **WHEN** zwei Bücher mit derselben ISBN angelegt werden
- **THEN** gelingen beide Vorgänge und die Bücher haben verschiedene Buch-IDs

### Requirement: Meldung bei internem Fehler
Für `InternalError` SHALL das System die festgelegte Dialogmeldung wörtlich liefern.

#### Scenario: Unerwarteter Fehler
- **WHEN** ein Anwendungsfall mit `InternalError` endet
- **THEN** lautet die Meldung „Ein unerwarteter Fehler ist aufgetreten. Ihre Daten wurden nicht verändert.“
