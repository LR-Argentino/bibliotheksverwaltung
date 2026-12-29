# Spec Delta

## Purpose

Legt die Datensätze der Bibliothek, die Hilfsstrukturen für Eingaben und Ergebnisse sowie das Anzeigeformat der IDs fest.

## ADDED Requirements

### Requirement: Datensatz Book
`Book` SHALL eine `class` mit privaten Feldern und je einer Lesefunktion sein und diese Felder haben: `id` (`uint32_t`), `isbn` (`std::string`, 10 oder 13 Ziffern ohne Bindestriche, gültige Prüfziffer), `title` (`std::string`, Pflicht, max. 200 Zeichen), `author` (`std::string`, Pflicht, max. 100 Zeichen), `year` (`uint16_t`, 1450 bis aktuelles Jahr), `borrowerId` (`uint32_t`) und `searchKey` (`std::string`).

#### Scenario: Buch mit allen Feldern
- **WHEN** ein `Book` mit gültigen Werten angelegt wird
- **THEN** liefert jede Lesefunktion den gesetzten Wert im angegebenen Typ, und das Buch ist verfügbar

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

### Requirement: Suchschlüssel eines Buchs
`searchKey` eines Buchs SHALL Titel, Autor und ISBN in Kleinbuchstaben enthalten, durch Zeilenumbruch getrennt. Umgewandelt werden A–Z, Ä, Ö und Ü. Er wird beim Laden und Ändern erzeugt und MUST NOT gespeichert werden.

#### Scenario: Suchschlüssel nach Änderung
- **WHEN** der Titel eines Buchs geändert wird
- **THEN** enthält `searchKey` den neuen Titel, den Autor und die ISBN in Kleinbuchstaben

#### Scenario: Suchschlüssel nach dem Laden
- **WHEN** ein Buch aus der Datei geladen wird
- **THEN** ist `searchKey` erzeugt, obwohl er nicht in der Datei steht

### Requirement: Datensatz Member
`Member` SHALL eine `class` mit privaten Feldern und je einer Lesefunktion sein und diese Felder haben: `id` (`uint32_t`, Ausweis-Nr.), `firstName` (Pflicht, max. 100 Zeichen), `lastName` (Pflicht, max. 100 Zeichen), `email` (Pflicht, gültiges Format, max. 254 Zeichen) und `searchKey`.

#### Scenario: Person mit allen Feldern
- **WHEN** ein `Member` mit gültigen Werten angelegt wird
- **THEN** liefert jede Lesefunktion den gesetzten Wert

### Requirement: Ausweis-Nr.
Die `id` einer Person SHALL fortlaufend vergeben werden. Angezeigt wird sie als „A-“ und 4 Ziffern.

#### Scenario: Anzeige der Ausweis-Nr.
- **WHEN** die Person mit der `id` 42 angezeigt wird
- **THEN** lautet die Ausweis-Nr. „A-0042“

### Requirement: Suchschlüssel einer Person
`searchKey` einer Person SHALL Vorname, Nachname und E-Mail in Kleinbuchstaben enthalten, durch Zeilenumbruch getrennt. Umgewandelt werden A–Z, Ä, Ö und Ü. Er wird beim Laden und Ändern erzeugt und MUST NOT gespeichert werden.

#### Scenario: Suchschlüssel nach Änderung
- **WHEN** der Nachname einer Person geändert wird
- **THEN** enthält `searchKey` Vorname, neuen Nachnamen und E-Mail in Kleinbuchstaben

#### Scenario: Suchschlüssel nach dem Laden
- **WHEN** eine Person aus der Datei geladen wird
- **THEN** ist `searchKey` erzeugt, obwohl er nicht in der Datei steht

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
