# domain-model Specification

## Purpose

Legt die Datensätze der Bibliothek, die Hilfsstrukturen für Eingaben und Ergebnisse sowie das Anzeigeformat der IDs fest.

## Requirements

### Requirement: Datensatz Book
`Book` SHALL eine `class` mit privaten Feldern und je einer Lesefunktion sein und diese Felder haben: `id` (`uint32_t`), `isbn` (`std::string`, 10 oder 13 Ziffern ohne Bindestriche, gültige Prüfziffer), `title` (`std::string`, Pflicht, max. 200 Zeichen), `author` (`std::string`, Pflicht, max. 100 Zeichen), `year` (`uint16_t`, 1450 bis aktuelles Jahr), `borrowerId` (`uint32_t`) und `searchKey` (`std::string`).

#### Scenario: Buch mit allen Feldern
- **WHEN** ein `Book` mit gültigen Werten angelegt wird
- **THEN** liefert jede Lesefunktion den gesetzten Wert im angegebenen Typ, und das Buch ist verfügbar

### Requirement: Buch ändern
`Book` SHALL mit `edit(isbn, title, author, year)` alle bearbeitbaren Felder zusammen ändern. `id` und `borrowerId` MUST dabei gleich bleiben.

#### Scenario: Ausgeliehenes Buch ändern
- **WHEN** ein an die Person 42 ausgeliehenes Buch mit `edit` geändert wird
- **THEN** liefern die Lesefunktionen die neuen Werte, `id` ist unverändert und `borrowerId` weiterhin 42

### Requirement: Buch-ID
Die `id` eines Buchs SHALL fortlaufend vergeben und nie wiederverwendet werden. Angezeigt wird sie als „B-“ und 5 Ziffern.

#### Scenario: Anzeige der Buch-ID
- **WHEN** das Buch mit der `id` 1042 angezeigt wird
- **THEN** lautet die Buch-ID „B-01042“

### Requirement: Ausleihstatus
`BookStatus` SHALL eine `enum class` mit `Available` und `Lent` sein. Der Status MUST genau dann `Lent` sein, wenn `borrowerId` ungleich 0 ist. `borrowerId` 0 bedeutet: nicht ausgeliehen. Der Status ist kein eigenes Feld, `status()` berechnet ihn aus `borrowerId`. `isAvailable()` gibt an, ob das Buch verfügbar ist. Geändert wird `borrowerId` nur mit `lendTo(memberId)` und `markReturned()`.

#### Scenario: Verfügbares Buch
- **WHEN** `borrowerId` 0 ist
- **THEN** ist der Status `Available` und `isAvailable()` liefert `true`

#### Scenario: Ausgeliehenes Buch
- **WHEN** `borrowerId` 42 ist
- **THEN** ist der Status `Lent` und `isAvailable()` liefert `false`

#### Scenario: Ausleihen und zurückgeben
- **WHEN** für ein verfügbares Buch `lendTo(42)` und danach `markReturned()` aufgerufen wird
- **THEN** ist es zuerst `Lent` mit `borrowerId` 42 und danach `Available` mit `borrowerId` 0

#### Scenario: Ausleihen mit der ID 0
- **WHEN** für ein verfügbares Buch `lendTo(0)` aufgerufen wird
- **THEN** bleibt es `Available` mit `borrowerId` 0

### Requirement: Suchform eines Textes
Das System SHALL einen UTF-8-Text für die Suche in eine Form umwandeln, in der Unterschiede der Groß- und Kleinschreibung bei allen Buchstaben entfallen, „ß“ und „ss“ gleich sind und zusammengesetzte und zerlegte Zeichen gleich sind. Ungültiges UTF-8 MUST unverändert zurückgegeben werden.

#### Scenario: Großbuchstaben und Umlaute
- **WHEN** „ÄRGER“ bzw. „Émile“ umgewandelt wird
- **THEN** ist das Ergebnis „ärger“ bzw. „émile“

#### Scenario: Eszett
- **WHEN** „Straße“ und „STRASSE“ umgewandelt werden
- **THEN** ist das Ergebnis jeweils „strasse“

#### Scenario: Zerlegter Umlaut
- **WHEN** „Ä“ einmal als ein Zeichen und einmal als „A“ mit kombinierendem Trema umgewandelt wird
- **THEN** ist das Ergebnis beide Male dasselbe „ä“ als ein Zeichen

#### Scenario: Ungültiges UTF-8
- **WHEN** ein Text umgewandelt wird, der mit dem einzelnen Byte `C3` endet
- **THEN** ist das Ergebnis der unveränderte Text

### Requirement: Suchschlüssel eines Buchs
`searchKey` eines Buchs SHALL Titel, Autor und ISBN in Suchform (→ „Suchform eines Textes“) enthalten, durch Zeilenumbruch getrennt. Er wird beim Laden und Ändern erzeugt und MUST NOT gespeichert werden.

#### Scenario: Suchschlüssel nach Änderung
- **WHEN** der Titel eines Buchs geändert wird
- **THEN** enthält `searchKey` den neuen Titel, den Autor und die ISBN in Suchform

#### Scenario: Suchschlüssel nach dem Laden
- **WHEN** ein Buch aus der Datei geladen wird
- **THEN** ist `searchKey` erzeugt, obwohl er nicht in der Datei steht

### Requirement: Datensatz Member
`Member` SHALL eine `class` mit privaten Feldern und je einer Lesefunktion sein und diese Felder haben: `id` (`uint32_t`, Ausweis-Nr.), `firstName` (Pflicht, max. 100 Zeichen), `lastName` (Pflicht, max. 100 Zeichen), `email` (Pflicht, gültiges Format, max. 254 Zeichen) und `searchKey`.

#### Scenario: Person mit allen Feldern
- **WHEN** ein `Member` mit gültigen Werten angelegt wird
- **THEN** liefert jede Lesefunktion den gesetzten Wert

### Requirement: Person ändern
`Member` SHALL mit `edit(firstName, lastName, email)` alle bearbeitbaren Felder zusammen ändern. `id` MUST dabei gleich bleiben.

#### Scenario: Person mit neuen Werten
- **WHEN** eine Person mit `edit` geändert wird
- **THEN** liefern die Lesefunktionen die neuen Werte, und `id` ist unverändert

### Requirement: Ausweis-Nr.
Die `id` einer Person SHALL fortlaufend vergeben werden. Angezeigt wird sie als „A-“ und 4 Ziffern.

#### Scenario: Anzeige der Ausweis-Nr.
- **WHEN** die Person mit der `id` 42 angezeigt wird
- **THEN** lautet die Ausweis-Nr. „A-0042“

### Requirement: Suchschlüssel einer Person
`searchKey` einer Person SHALL Vorname, Nachname und E-Mail in Suchform (→ „Suchform eines Textes“) enthalten. Vorname und Nachname MUST durch ein Leerzeichen getrennt sein, Nachname und E-Mail durch einen Zeilenumbruch. Er wird beim Laden und Ändern erzeugt und MUST NOT gespeichert werden.

#### Scenario: Suchschlüssel nach Änderung
- **WHEN** der Nachname einer Person geändert wird
- **THEN** enthält `searchKey` Vorname, neuen Nachnamen und E-Mail in Suchform

#### Scenario: Suchschlüssel nach dem Laden
- **WHEN** eine Person aus der Datei geladen wird
- **THEN** ist `searchKey` erzeugt, obwohl er nicht in der Datei steht

#### Scenario: Aufbau des Suchschlüssels
- **WHEN** Erika Mustermann mit der E-Mail „erika@example.org“ angelegt wird
- **THEN** besteht `searchKey` aus „erika mustermann“, einem Zeilenumbruch und „erika@example.org“

### Requirement: Datensatz Transaction
`Transaction` SHALL ein `struct` mit diesen Feldern sein: `id` (`uint32_t`, fortlaufend), `type` (`enum class TransactionType { Lend, Return }`), `bookId` und `memberId` (`uint32_t`), `timestamp` (`std::chrono::sys_seconds`, in der Datei `int64_t` als Sekunden seit 1.1.1970), `bookTitle` und `memberName`.

#### Scenario: Zeitstempel in Sekunden seit 1970
- **WHEN** ein Vorgang mit dem Zeitpunkt 2.1.1970, 00:00:00 UTC in die Datei geschrieben wird
- **THEN** steht dort der `int64_t`-Wert 86400

### Requirement: Kopien im Vorgang
`bookTitle` SHALL eine Kopie des Titels und `memberName` eine Kopie von Vor- und Nachname zum Zeitpunkt des Vorgangs sein. So bleibt der Bericht lesbar, auch nachdem Buch oder Person gelöscht wurden.

#### Scenario: Titel später geändert
- **WHEN** der Titel eines Buchs nach einem Vorgang geändert wird
- **THEN** enthält der Vorgang weiterhin den Titel zum Zeitpunkt des Vorgangs

### Requirement: Eingabestrukturen
`BookInput` und `MemberInput` SHALL als `struct` die rohen Texteingaben aus den Dialogen aufnehmen.

#### Scenario: Rohe Eingabe
- **WHEN** im Dialog der Text „ 19x5 “ als Erscheinungsjahr eingegeben wird
- **THEN** enthält `BookInput` genau diesen Text, ungeprüft und unverändert

### Requirement: Ergebnis einer Operation
`Result<T>` SHALL eine `class` mit privaten Feldern sein: ein `ErrorCode`, eine Meldung als `std::string`, ein `std::vector<FieldError>` und ein `std::optional<T>`. Sie bietet `ok()`, `code()`, `message()`, `fieldErrors()` und `value()` an. `value()` MUST genau dann gesetzt sein, wenn `code()` gleich `Ok` ist. Erzeugt wird es nur mit `success(value)` oder `failure(code, message, fieldErrors)`. `FieldError` SHALL ein `struct` sein und `std::string field` und `std::string message` enthalten.

#### Scenario: Erfolg
- **WHEN** eine Operation gelingt
- **THEN** liefert `ok()` `true`, `code()` `Ok`, und `value()` ist gesetzt

#### Scenario: Fehler
- **WHEN** eine Operation mit `InvalidInput` scheitert
- **THEN** liefert `ok()` `false`, `code()` `InvalidInput`, `message()` den Meldungstext, und `value()` ist leer

#### Scenario: Fehler mit dem Code Ok
- **WHEN** ein Fehlerergebnis mit `failure(Ok, …)` erzeugt wird
- **THEN** liefert `code()` `InternalError`, und `value()` ist leer

### Requirement: Fehlercodes
`ErrorCode` SHALL eine `enum class` mit genau diesen Werten sein: `Ok`, `InvalidInput`, `NotFound`, `BookNotAvailable`, `BookNotLent`, `HasOpenLoans`, `StorageError`, `CorruptFile`, `InternalError`.

#### Scenario: Vollständige Liste
- **WHEN** alle Werte von `ErrorCode` aufgezählt werden
- **THEN** sind es genau die neun genannten Werte

### Requirement: Struktur des Tagesberichts
`DailyReport` SHALL eine `class` sein, die das Datum, die Anzahl der Ausleihen, die Anzahl der Rückgaben und einen `std::vector<Transaction>` liefert. Beide Anzahlen MUST zur Liste der Vorgänge passen, sie werden aus ihr ermittelt.

#### Scenario: Bericht mit Vorgängen
- **WHEN** ein `DailyReport` mit einem Datum und einer Liste aus zwei Ausleihen und einer Rückgabe angelegt wird
- **THEN** liefert er das Datum, die Anzahlen 2 und 1 und drei Vorgänge

### Requirement: IDs formatieren
`IdFormat` SHALL mit `formatBookId(id)` und `formatMemberId(id)` die Anzeigeform einer ID liefern.

#### Scenario: Buch-ID formatieren
- **WHEN** `formatBookId(1042)` aufgerufen wird
- **THEN** ist das Ergebnis „B-01042“

#### Scenario: Ausweis-Nr. formatieren
- **WHEN** `formatMemberId(42)` aufgerufen wird
- **THEN** ist das Ergebnis „A-0042“

#### Scenario: Mehr Stellen als die Mindestbreite
- **WHEN** `formatBookId(100000)` bzw. `formatMemberId(10000)` aufgerufen wird
- **THEN** ist das Ergebnis „B-100000“ bzw. „A-10000“

### Requirement: IDs einlesen
`IdFormat` SHALL mit `parseBookId(text)` und `parseMemberId(text)` eine Eingabe in eine ID umwandeln. Das Präfix ist optional, Groß- und Kleinschreibung sind egal. Ein falsches Präfix MUST zu `InvalidInput` führen.

#### Scenario: Gültige Schreibweisen
- **WHEN** `parseBookId` mit „B-01042“, „1042“ oder „b-1042“ aufgerufen wird
- **THEN** ist das Ergebnis jeweils 1042

#### Scenario: Falsches Präfix
- **WHEN** `parseBookId("A-0042")` aufgerufen wird
- **THEN** ist das Ergebnis `InvalidInput`

#### Scenario: Keine gültige Zahl
- **WHEN** `parseBookId` mit „B-“ oder „B-12x“ aufgerufen wird
- **THEN** ist das Ergebnis jeweils `InvalidInput`

#### Scenario: Ausweis-Nr. einlesen
- **WHEN** `parseMemberId` mit „A-0042“, „42“ oder „a-42“ aufgerufen wird
- **THEN** ist das Ergebnis jeweils 42
