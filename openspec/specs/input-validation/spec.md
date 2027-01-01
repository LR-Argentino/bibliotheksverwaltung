# input-validation Specification

## Purpose

Erkennt fehlerhafte Eingaben, bevor sie den Datenbestand erreichen, und erklärt sie mit festgelegten deutschen Meldungen.

## Requirements

### Requirement: Bereinigung der Eingaben
Vor jeder Prüfung SHALL das System Leerzeichen am Anfang und Ende sowie Steuerzeichen entfernen, bei der ISBN zusätzlich die Bindestriche.

#### Scenario: Leerzeichen und Steuerzeichen
- **WHEN** der Titel „  Der Process“ mit einem angehängten Steuerzeichen geprüft wird
- **THEN** wird mit „Der Process“ weitergearbeitet

#### Scenario: Titel nur aus Leerzeichen
- **WHEN** der Titel nur aus Leerzeichen besteht
- **THEN** ist er nach der Bereinigung leer und das Ergebnis ist `InvalidInput`

### Requirement: Validator sammelt alle Feldfehler
Der `Validator` SHALL `validateBook(input)`, `validateMember(input)`, `isValidIsbn(isbn)` und `isValidEmail(email)` anbieten. Er MUST alle Feldfehler in `fieldErrors()` sammeln, damit die Oberfläche sie gleichzeitig anzeigen kann.

#### Scenario: Mehrere fehlerhafte Felder
- **WHEN** mehrere Felder gleichzeitig fehlerhaft sind
- **THEN** stehen alle Feldfehler in `fieldErrors()`

### Requirement: Titel prüfen
Der Titel MUST nicht leer sein und SHALL höchstens 200 Zeichen haben. Bei allen Höchstlängen zählen Unicode-Zeichen, nicht Bytes.

#### Scenario: Titel mit 200 Zeichen
- **WHEN** der Titel genau 200 Zeichen hat
- **THEN** ist er gültig

#### Scenario: Titel mit 201 Zeichen
- **WHEN** der Titel 201 Zeichen hat
- **THEN** ist das Ergebnis `InvalidInput`

#### Scenario: Titel mit 200 Umlauten
- **WHEN** der Titel aus 200 Umlauten besteht
- **THEN** ist er gültig, obwohl er 400 Byte belegt

### Requirement: Autor prüfen
Der Autor MUST nicht leer sein und SHALL höchstens 100 Zeichen haben.

#### Scenario: Autor an der Höchstlänge
- **WHEN** der Autor 100 bzw. 101 Zeichen hat
- **THEN** ist er gültig bzw. das Ergebnis ist `InvalidInput`

#### Scenario: Autor leer
- **WHEN** der Autor leer ist
- **THEN** ist das Ergebnis `InvalidInput`

### Requirement: ISBN prüfen
Die ISBN SHALL ohne Bindestriche 10 oder 13 Stellen haben. „X“ ist nur als letzte Stelle einer ISBN-10 erlaubt. Die Prüfziffer MUST stimmen: ISBN-10 mit Modulo 11, ISBN-13 mit Modulo 10.

#### Scenario: Gültige ISBN-13
- **WHEN** die ISBN „978-3-16-148410-0“ geprüft wird
- **THEN** ist sie gültig und die Bindestriche sind entfernt

#### Scenario: Gültige ISBN-10 mit X
- **WHEN** eine ISBN-10 mit „X“ als korrekter Prüfziffer geprüft wird
- **THEN** ist sie gültig

#### Scenario: Falsche Prüfziffer
- **WHEN** die Prüfziffer nicht stimmt
- **THEN** ist das Ergebnis `InvalidInput`

#### Scenario: Falsche Länge oder X in der Mitte
- **WHEN** die ISBN 12 Stellen hat oder „X“ in der Mitte steht
- **THEN** ist das Ergebnis jeweils `InvalidInput`

#### Scenario: Kleines x als Prüfziffer
- **WHEN** eine sonst gültige ISBN-10 mit „x“ endet
- **THEN** ist sie gültig und wird mit „X“ gespeichert

### Requirement: Erscheinungsjahr prüfen
Das Erscheinungsjahr SHALL zwischen 1450 und dem aktuellen Jahr liegen, beide Grenzen eingeschlossen.

#### Scenario: Untere Grenze
- **WHEN** das Jahr 1449 bzw. 1450 geprüft wird
- **THEN** ist es ungültig bzw. gültig

#### Scenario: Obere Grenze
- **WHEN** das aktuelle Jahr bzw. das Folgejahr geprüft wird
- **THEN** ist es gültig bzw. ungültig

### Requirement: Vorname und Nachname prüfen
Vorname und Nachname MUST nicht leer sein und SHALL jeweils höchstens 100 Zeichen haben.

#### Scenario: Name an der Höchstlänge
- **WHEN** Vorname oder Nachname 100 bzw. 101 Zeichen hat
- **THEN** ist das Feld gültig bzw. das Ergebnis ist `InvalidInput`

#### Scenario: Name leer
- **WHEN** Vorname oder Nachname leer ist
- **THEN** ist das Ergebnis `InvalidInput`

### Requirement: E-Mail prüfen
Die E-Mail SHALL genau ein „@“ mit Text davor und danach, einen Punkt im Teil nach dem „@“, keine Leerzeichen und höchstens 254 Zeichen haben.

#### Scenario: Gültige E-Mail
- **WHEN** „name@beispiel.de“ geprüft wird
- **THEN** ist die E-Mail gültig

#### Scenario: Ungültige E-Mail
- **WHEN** „name@“ oder „name beispiel@x.de“ geprüft wird
- **THEN** ist die E-Mail jeweils ungültig

#### Scenario: E-Mail an der Höchstlänge
- **WHEN** eine sonst gültige E-Mail 254 bzw. 255 Zeichen hat
- **THEN** ist sie gültig bzw. ungültig

### Requirement: ID-Eingaben prüfen
Bei Ausleihe und Rückgabe SHALL das Präfix, falls angegeben, zum Feld passen und die Zahl größer als 0 sein. Ob der Datensatz existiert, prüft die Geschäftsregel zu `NotFound`.

#### Scenario: ID gleich 0
- **WHEN** „B-00000“ als Buch-ID oder „A-0000“ als Ausweis-Nr. eingegeben wird
- **THEN** ist das Ergebnis jeweils `InvalidInput`

### Requirement: Datum prüfen
Das Datum für den Tagesbericht MUST ein gültiges Datum sein.

#### Scenario: Ungültiges Datum
- **WHEN** der 30.02.2026 geprüft wird
- **THEN** ist das Ergebnis `InvalidInput`

### Requirement: Suchbegriff prüfen
Ein Suchbegriff SHALL höchstens 100 Zeichen haben. Ein leerer Suchbegriff MUST gültig sein und alle Datensätze zeigen.

#### Scenario: Suchbegriff an der Höchstlänge
- **WHEN** der Suchbegriff 100 bzw. 101 Zeichen hat
- **THEN** ist er gültig bzw. das Ergebnis ist `InvalidInput`

#### Scenario: Leerer Suchbegriff
- **WHEN** der Suchbegriff leer ist
- **THEN** ist er gültig und steht für alle Datensätze

### Requirement: IDs nicht eingebbar
Buch-ID und Ausweis-Nr. MUST beim Anlegen nicht eingebbar sein. Das Programm vergibt sie.

#### Scenario: Eingabe ohne ID
- **WHEN** ein Buch oder eine Person angelegt wird
- **THEN** enthalten `BookInput` und `MemberInput` kein Feld für die ID

### Requirement: Feldmeldungen
Für `InvalidInput` SHALL das System am Feld die festgelegten Meldungen wörtlich liefern. Namen, Titel, IDs, Dateinamen und `{aktuelles Jahr}` sind Platzhalter für die echten Werte.

#### Scenario: Pflichtfeld leer
- **WHEN** der Titel leer ist
- **THEN** lautet die Meldung „Bitte geben Sie einen Titel ein.“

#### Scenario: ISBN mit falscher Länge
- **WHEN** die ISBN nicht 10 oder 13 Stellen hat
- **THEN** lautet die Meldung „Die ISBN muss 10 oder 13 Ziffern haben.“

#### Scenario: ISBN mit falscher Prüfziffer
- **WHEN** die Prüfziffer der ISBN nicht stimmt
- **THEN** lautet die Meldung „Diese ISBN ist ungültig. Bitte prüfen Sie die Eingabe.“

#### Scenario: E-Mail ungültig
- **WHEN** die E-Mail ungültig ist
- **THEN** lautet die Meldung „Bitte geben Sie eine gültige E-Mail-Adresse ein, z. B. name@beispiel.de.“

#### Scenario: Jahr außerhalb des Bereichs
- **WHEN** das Erscheinungsjahr außerhalb des Bereichs liegt
- **THEN** lautet die Meldung „Das Erscheinungsjahr muss zwischen 1450 und {aktuelles Jahr} liegen.“

#### Scenario: Meldung bei falschem Präfix
- **WHEN** „A-0042“ als Buch-ID eingegeben wird
- **THEN** lautet die Meldung „‚A-0042‘ ist eine Ausweis-Nr. Bitte geben Sie eine Buch-ID ein (B-…).“

#### Scenario: Weitere Feldmeldungen
- **WHEN** einer der Fälle aus der folgenden Tabelle eintritt
- **THEN** lautet die Meldung wörtlich wie in der Tabelle, Werte in ‚…‘ stehen für die Eingabe

| Fall | Meldung |
|---|---|
| Autor leer | „Bitte geben Sie einen Autor ein.“ |
| ISBN leer | „Bitte geben Sie eine ISBN ein.“ |
| Erscheinungsjahr leer | „Bitte geben Sie ein Erscheinungsjahr ein.“ |
| Vorname leer | „Bitte geben Sie einen Vornamen ein.“ |
| Nachname leer | „Bitte geben Sie einen Nachnamen ein.“ |
| E-Mail leer | „Bitte geben Sie eine E-Mail-Adresse ein.“ |
| Titel zu lang | „Der Titel darf höchstens 200 Zeichen haben.“ |
| Autor zu lang | „Der Autor darf höchstens 100 Zeichen haben.“ |
| Vorname zu lang | „Der Vorname darf höchstens 100 Zeichen haben.“ |
| Nachname zu lang | „Der Nachname darf höchstens 100 Zeichen haben.“ |
| E-Mail zu lang | „Die E-Mail-Adresse darf höchstens 254 Zeichen haben.“ |
| ISBN mit unzulässigem Zeichen oder „X“ an falscher Stelle | „Die ISBN darf nur Ziffern und Bindestriche enthalten, ein ‚X‘ nur als letzte Stelle einer ISBN-10.“ |
| Buch-ID leer | „Bitte geben Sie eine Buch-ID ein (B-…).“ |
| Ausweis-Nr. leer | „Bitte geben Sie eine Ausweis-Nr. ein (A-…).“ |
| Buch-ID im Feld Ausweis-Nr. | „‚B-01042‘ ist eine Buch-ID. Bitte geben Sie eine Ausweis-Nr. ein (A-…).“ |
| Buch-ID keine gültige Zahl oder 0 | „‚B-12x‘ ist keine gültige Buch-ID. Bitte prüfen Sie die Eingabe, z. B. B-01042.“ |
| Ausweis-Nr. keine gültige Zahl oder 0 | „‚A-12x‘ ist keine gültige Ausweis-Nr. Bitte prüfen Sie die Eingabe, z. B. A-0042.“ |
| Datum ungültig | „Bitte geben Sie ein gültiges Datum ein.“ |
| Suchbegriff zu lang | „Der Suchbegriff darf höchstens 100 Zeichen haben.“ |

### Requirement: Meldungen zu Dateifehlern
Für `StorageError` und `CorruptFile` SHALL das System die festgelegten Meldungen wörtlich liefern, mit dem Namen der betroffenen Datei.

#### Scenario: Speichern fehlgeschlagen
- **WHEN** das Speichern von `buecher.dat` fehlschlägt
- **THEN** lautet die Meldung für Dialog und Statusleiste „Die Änderung konnte nicht gespeichert werden (buecher.dat). Bitte prüfen Sie den Speicherplatz und versuchen Sie es erneut.“

#### Scenario: Datei beschädigt
- **WHEN** `ausleihende.dat` beim Start beschädigt ist
- **THEN** lautet die Meldung für den Dialog beim Start „Die Datei ausleihende.dat ist beschädigt oder hat ein unbekanntes Format. Das Programm wird beendet, die Datei bleibt unverändert.“

#### Scenario: Unbekannte Formatversion
- **WHEN** `buecher.dat` beim Start die unbekannte Formatversion 2 hat
- **THEN** folgt auf die Meldung zur beschädigten Datei der Satz „Die Datei hat die Formatversion 2, unterstützt wird Version 1.“
