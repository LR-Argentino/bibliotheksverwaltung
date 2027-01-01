# binary-storage Specification

## Purpose

Speichert Bücher, Ausleihende und Vorgänge absturzsicher in drei Binärdateien und erkennt beschädigte oder unbekannte Dateien beim Laden.

## Requirements

### Requirement: Speicherschnittstelle
`IStorage` SHALL die Funktionen `loadAll()`, `saveBooks(list, nextId)`, `saveMembers(list, nextId)` und `saveTransactions(list, nextId)` festlegen. `nextId` ist die nächste freie ID, `loadAll()` liefert sie je Datenspeicher zurück.

#### Scenario: Austauschbarer Speicher
- **WHEN** Code nur gegen `IStorage` geschrieben ist
- **THEN** arbeitet er ohne Änderung mit `BinaryStorage` und mit `MemoryStorage`

### Requirement: Drei Binärdateien
`BinaryStorage` SHALL `IStorage` mit den Dateien `buecher.dat`, `ausleihende.dat` und `vorgaenge.dat` im Ordner `daten/` umsetzen. Der Ordner wird als `std::filesystem::path` übergeben und beim ersten Speichern angelegt. Es bietet dafür `readHeader(file)` und `writeAtomic(path, data)`.

#### Scenario: Eine Datei je Datenspeicher
- **WHEN** Bücher, Personen und Vorgänge gespeichert werden
- **THEN** liegen sie in `daten/buecher.dat`, `daten/ausleihende.dat` und `daten/vorgaenge.dat`

#### Scenario: Ordner mit Umlauten
- **WHEN** der Pfad des übergebenen Ordners Umlaute enthält, z. B. „Jürgen“
- **THEN** gelingen Speichern und Laden auf macOS und Windows

### Requirement: Lesen und Schreiben von Werten
`BinaryReader` SHALL `readU32()` und `readString()`, `BinaryWriter` SHALL `writeU32(value)` und `writeString(text)` anbieten.

#### Scenario: Zahl schreiben und lesen
- **WHEN** eine Zahl geschrieben und wieder gelesen wird
- **THEN** ist der Wert gleich und die Bytes stehen in Little-Endian

#### Scenario: Texte schreiben und lesen
- **WHEN** ein leerer Text und ein Text mit Umlauten geschrieben und wieder gelesen werden
- **THEN** sind die Texte nach dem Lesen gleich

#### Scenario: Zu große Längenangabe
- **WHEN** ein Text mit zu großer Längenangabe gelesen wird
- **THEN** meldet der `BinaryReader` einen Fehler, statt abzustürzen

### Requirement: Speicher für Tests
`MemoryStorage` SHALL `IStorage` nur im Arbeitsspeicher umsetzen, für Unit-Tests. `FailingStorage`, eine zweite Testvariante von `IStorage`, SHALL Schreibfehler simulieren.

#### Scenario: Speichern im Arbeitsspeicher
- **WHEN** ein Test über `MemoryStorage` speichert und lädt
- **THEN** erhält er dieselben Daten und es entsteht keine Datei

#### Scenario: Simulierter Schreibfehler
- **WHEN** ein Test über `FailingStorage` speichert
- **THEN** ist das Ergebnis `StorageError`

### Requirement: Dateikopf
Jede der drei Dateien SHALL beginnen mit: Kennung (4 Byte: `BIBB`, `BIBM` bzw. `BIBT`), Formatversion (2 Byte, aktuell 1), nächste freie ID (`uint32_t`, 4 Byte) und Anzahl der Datensätze (`uint32_t`, 4 Byte).

#### Scenario: Kopf einer Buchdatei
- **WHEN** zwei Bücher gespeichert sind und die nächste freie ID 3 ist
- **THEN** beginnt `buecher.dat` mit `BIBB`, Version 1, nächster freier ID 3 und Anzahl 2

#### Scenario: Kennung je Datei
- **WHEN** alle drei Dateien geschrieben werden
- **THEN** tragen `buecher.dat`, `ausleihende.dat` und `vorgaenge.dat` die Kennungen `BIBB`, `BIBM` und `BIBT`

### Requirement: Datensätze in der Datei
Nach dem Kopf SHALL jede Datei die Datensätze mit variabler Größe enthalten, die Felder in der Reihenfolge der Datensatz-Definition in `domain-model`. `searchKey` MUST NOT gespeichert werden.

#### Scenario: Feldreihenfolge eines Buchs
- **WHEN** ein Buch gespeichert wird
- **THEN** stehen `id`, `isbn`, `title`, `author`, `year`, `status` und `borrowerId` in dieser Reihenfolge in der Datei, ohne `searchKey`

### Requirement: Prüfsumme
Jede Datei SHALL mit einer 4 Byte großen CRC32-Prüfsumme über alle vorherigen Bytes enden.

#### Scenario: Bekannter Prüfwert
- **WHEN** die CRC32 von „123456789“ berechnet wird
- **THEN** ist das Ergebnis `0xCBF43926`

### Requirement: Kodierung der Zahlen
Zahlen SHALL in Little-Endian mit fester Breite gespeichert werden: `id`, `bookId`, `memberId` und `borrowerId` mit 4 Byte, `year` mit 2 Byte, `status` und `type` mit 1 Byte, `timestamp` mit 8 Byte (`int64_t`).

#### Scenario: Feldbreiten
- **WHEN** ein Buch und ein Vorgang gespeichert werden
- **THEN** belegt jedes Zahlenfeld genau die festgelegte Anzahl Bytes in Little-Endian

### Requirement: Kodierung der Texte
Ein Text SHALL als Länge in Byte (`uint32_t`) gefolgt von den UTF-8-Bytes ohne Nullterminator gespeichert werden.

#### Scenario: Länge in Byte
- **WHEN** der Text „Ä“ geschrieben wird
- **THEN** stehen in der Datei die Länge 2 und danach die zwei UTF-8-Bytes

#### Scenario: Gleiche Bytes auf beiden Systemen
- **WHEN** ein Text mit einer Länge von 10 Byte unter macOS und unter Windows in eine Datei geschrieben wird
- **THEN** steht die Länge jeweils als `0A 00 00 00` in der Datei, ohne zusätzliches Byte

### Requirement: Laden beim Start
Beim Start SHALL das System alle drei Dateien in den Arbeitsspeicher laden. Fehlt eine Datei, MUST der Bestand leer sein und kein Fehler entstehen.

#### Scenario: Alle Dateien vorhanden
- **WHEN** `loadAll()` bei drei gültigen Dateien aufgerufen wird
- **THEN** stehen alle Bücher, Personen und Vorgänge im Arbeitsspeicher

#### Scenario: Datei fehlt
- **WHEN** eine Datei beim Start fehlt
- **THEN** ist ihr Bestand leer und es wird kein Fehler gemeldet

### Requirement: Prüfung beim Laden
Beim Laden SHALL das System Kennung, Version, Textlängen und Prüfsumme prüfen. Ist eine Datei beschädigt oder hat sie eine unbekannte Version, MUST das Ergebnis `CorruptFile` sein. Die Meldung nennt den Dateinamen, die Datei bleibt unverändert.

#### Scenario: Beschädigte Datei laden
- **WHEN** Kennung, Version, eine Textlänge oder die Prüfsumme nicht stimmt
- **THEN** ist das Ergebnis jeweils `CorruptFile`, die Meldung nennt den Dateinamen und die Datei ist unverändert

### Requirement: Absturzsicheres Speichern
Beim Speichern SHALL das System erst eine temporäre Datei schreiben und dann die alte Datei ersetzen. Geschrieben wird nur die Datei des betroffenen Datenspeichers. Der Speicherzeitpunkt MUST für die Statusleiste zurückgemeldet werden.

#### Scenario: Erfolgreich speichern
- **WHEN** `saveBooks(list, nextId)` gelingt
- **THEN** ist `buecher.dat` ersetzt, die anderen Dateien sind unverändert und der Speicherzeitpunkt wird zurückgemeldet

### Requirement: Fehler beim Speichern
Schlägt das Speichern fehl, MUST das Ergebnis `StorageError` sein und der Inhalt der Dateien gleich bleiben.

#### Scenario: Schreiben nicht möglich
- **WHEN** die temporäre Datei nicht geschrieben werden kann
- **THEN** ist das Ergebnis `StorageError` und die alte Datei ist unverändert

#### Scenario: Schreibgeschützte Zieldatei
- **WHEN** die vorhandene Datei schreibgeschützt ist
- **THEN** ist das Ergebnis `StorageError` und die Datei wird nicht ersetzt

#### Scenario: Ersetzen nicht möglich
- **WHEN** die temporäre Datei geschrieben ist, die alte Datei aber nicht ersetzt werden kann
- **THEN** ist das Ergebnis `StorageError`, die alte Datei ist unverändert und die temporäre Datei ist entfernt
