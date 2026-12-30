# Tasks

**Lernmodus (gilt für /opsx:apply):** Die KI erklärt den Task, schlägt Testfälle vor und prüft meinen Code (Review). Produktivcode schreibt sie nur, wenn ich ausdrücklich darum bitte, und erklärt ihn dann Zeile für Zeile. Wird ein Fehler gefunden, entsteht zuerst ein Test, der ihn nachweist, dann die Behebung.

**Fertig-Kriterium:** „rot“ = der Test läuft (oder kompiliert nur wegen des fehlenden Codes nicht) und scheitert aus dem erwarteten Grund. „grün“ = der Test und alle vorherigen Tests bestehen.

## 1. Vorbereitung

- [x] 1.1 Vorschläge am Ende von design.md bestätigen oder ändern (OE-2.3, OE-2.10) und in die Specs übernehmen. Fertig: kein Vorschlag mehr offen.
- [x] 1.2 Feature-Branch `add-domain-validation-storage` anlegen. Fertig: `git branch --show-current` zeigt ihn.

## 2. Datensätze und Hilfsstrukturen (domain-model)

- [x] 2.1 Test schreiben: Lesefunktionen (noch ohne `searchKey`), `isAvailable()`, `lendTo(memberId)` und `markReturned()` von `Book` (→ „Datensatz Book“, „Ausleihstatus“). Fertig: rot.
- [x] 2.2 `BookStatus` und `Book` anlegen. Fertig: grün.
- [x] 2.3 Test schreiben: Lesefunktionen von `Member` (noch ohne `searchKey`), Felder von `Transaction`, Kopien im Vorgang (→ „Datensatz Member“, „Datensatz Transaction“, „Kopien im Vorgang“). Fertig: rot.
- [x] 2.4 `Member`, `TransactionType` und `Transaction` anlegen. Fertig: grün.
- [x] 2.5 Test schreiben: Erfolg und Fehler von `Result<T>`, `value()` nur bei `Ok` gesetzt, Liste der Fehlercodes (→ „Ergebnis einer Operation“, „Fehlercodes“). Fertig: rot.
- [x] 2.6 `ErrorCode`, `FieldError` und `Result<T>` anlegen. Fertig: grün.
- [x] 2.7 Test schreiben: `BookInput`, `MemberInput` ohne ID-Feld, `DailyReport` mit Anzahlen aus der Liste (→ „Eingabestrukturen“, „Struktur des Tagesberichts“, input-validation „IDs nicht eingebbar“). Fertig: rot.
- [x] 2.8 `BookInput`, `MemberInput` und `DailyReport` anlegen. Fertig: grün.
- [x] 2.9 Version-Platzhalter samt Test und Bezug in `app/src/main.cpp` entfernen. Fertig: Suche nach `Version.hpp` ohne Treffer, App startet, Tests grün.

## 3. Suchschlüssel und ID-Format (domain-model)

- [x] 3.1 utf8proc 2.12.0 per FetchContent in `libs/core/CMakeLists.txt` einbinden und mit `bib_core` verknüpfen. Fertig: Konfigurieren und Bauen gelingen, bisherige Tests grün.
- [x] 3.2 Test schreiben: Großbuchstaben, Umlaute, „É“, „ß“, zerlegter Umlaut, leerer Text, ungültiges UTF-8 (→ „Suchform eines Textes“). Fertig: rot.
- [x] 3.3 Umwandlung in die Suchform mit utf8proc umsetzen. Fertig: grün, auch mit Sanitizern.
- [x] 3.4 Test schreiben: `searchKey` für Buch und Person nach dem Anlegen und nach `edit(…)` (→ „Buch ändern“, „Person ändern“, „Suchschlüssel eines Buchs“, „Suchschlüssel einer Person“). Fertig: rot.
- [x] 3.5 `edit(…)` und Erzeugung von `searchKey` in `Book` und `Member` umsetzen. Fertig: grün.
- [x] 3.6 Test schreiben: `formatBookId(1042)`, `formatMemberId(42)` (→ „IDs formatieren“, „Buch-ID“, „Ausweis-Nr.“). Fertig: rot.
- [x] 3.7 `formatBookId(id)` und `formatMemberId(id)` umsetzen. Fertig: grün.
- [x] 3.8 Test schreiben: gültige Schreibweisen, falsches Präfix, „B-“, „B-12x“, ID 0 (→ „IDs einlesen“, input-validation „ID-Eingaben prüfen“). Fertig: rot.
- [x] 3.9 `parseBookId(text)` und `parseMemberId(text)` umsetzen. Fertig: grün.

## 4. Eingabeprüfung (input-validation)

- [ ] 4.1 Test schreiben: Leerzeichen, Steuerzeichen, Bindestriche der ISBN (→ „Bereinigung der Eingaben“). Fertig: rot.
- [ ] 4.2 Bereinigung umsetzen. Fertig: grün.
- [ ] 4.3 Test schreiben: gültige ISBN-13 und ISBN-10 mit „X“, kleines „x“, falsche Prüfziffer, 12 Stellen, „X“ in der Mitte (→ „ISBN prüfen“). Fertig: rot.
- [ ] 4.4 `isValidIsbn(isbn)` umsetzen. Fertig: grün.
- [ ] 4.5 Test schreiben: gültige und ungültige E-Mails, 254 und 255 Zeichen (→ „E-Mail prüfen“). Fertig: rot.
- [ ] 4.6 `isValidEmail(email)` umsetzen. Fertig: grün.
- [ ] 4.7 Test schreiben: Titel 200/201, Autor 100/101, Jahr 1449/1450/aktuell/Folgejahr (→ „Titel prüfen“, „Autor prüfen“, „Erscheinungsjahr prüfen“). Fertig: rot.
- [ ] 4.8 `validateBook(input)` umsetzen. Fertig: grün.
- [ ] 4.9 Test schreiben: Vor- und Nachname leer, 100/101 Zeichen (→ „Vorname und Nachname prüfen“). Fertig: rot.
- [ ] 4.10 `validateMember(input)` umsetzen. Fertig: grün.
- [ ] 4.11 Test schreiben: mehrere fehlerhafte Felder gleichzeitig (→ „Validator sammelt alle Feldfehler“). Fertig: rot oder bereits grün, dann im Review begründen.
- [ ] 4.12 Sammeln aller Feldfehler vervollständigen. Fertig: grün.
- [ ] 4.13 Test schreiben: alle Meldungstexte wörtlich (→ „Feldmeldungen“, „Meldungen zu Dateifehlern“). Fertig: rot.
- [ ] 4.14 Meldungstexte umsetzen. Fertig: grün.

## 5. Bytes lesen und schreiben (binary-storage)

- [ ] 5.1 Test schreiben: Zahl als Little-Endian, feste Breiten (→ „Zahl schreiben und lesen“, „Kodierung der Zahlen“). Fertig: rot.
- [ ] 5.2 Zahlen in `BinaryWriter` und `BinaryReader` umsetzen. Fertig: grün.
- [ ] 5.3 Test schreiben: leerer Text, Umlaute, Länge in Byte, Text mit 10 Byte in einer echten Datei, zu große Längenangabe (→ „Lesen und Schreiben von Werten“, „Kodierung der Texte“, „Gleiche Bytes auf beiden Systemen“). Fertig: rot.
- [ ] 5.4 `writeString(text)` und `readString()` umsetzen. Fertig: grün, auch mit Sanitizern.
- [ ] 5.5 Test schreiben: CRC32 von „123456789“ (→ „Prüfsumme“). Fertig: rot.
- [ ] 5.6 CRC32 umsetzen. Fertig: grün.

## 6. Speicher (binary-storage)

- [ ] 6.1 Test schreiben: Speichern und Laden mit `MemoryStorage`, simulierter Schreibfehler (→ „Speicherschnittstelle“, „Speicher für Tests“). Fertig: rot.
- [ ] 6.2 `IStorage`, `MemoryStorage` und `FailingStorage` umsetzen. Fertig: grün.
- [ ] 6.3 Test schreiben: Dateikopf und Kennungen (→ „Dateikopf“). Fertig: rot.
- [ ] 6.4 Kopf schreiben und `readHeader(file)` umsetzen. Fertig: grün.
- [ ] 6.5 Test schreiben: Feldreihenfolge von Büchern, Personen und Vorgängen ohne `searchKey` (→ „Datensätze in der Datei“). Fertig: rot.
- [ ] 6.6 Datensätze schreiben und lesen, `searchKey` beim Laden erzeugen (→ „Suchschlüssel nach dem Laden“). Fertig: grün.
- [ ] 6.7 Test schreiben: erfolgreiches Speichern mit Speicherzeitpunkt, Schreiben nicht möglich, schreibgeschützte Datei, Ersetzen nicht möglich (→ „Absturzsicheres Speichern“, „Fehler beim Speichern“). „Schreiben nicht möglich“ löst ein Ordner an der Stelle der temporären Datei aus, „Ersetzen nicht möglich“ ein nicht leerer Ordner an der Stelle der Zieldatei. Schreibgeschützte Ordner taugen nicht, weil Windows den Schreibschutz bei Ordnern ignoriert. Fertig: rot.
- [ ] 6.8 `writeAtomic(path, data)` und die drei Speicherfunktionen umsetzen. Fertig: grün.
- [ ] 6.9 Test schreiben: alle Dateien vorhanden, Datei fehlt, Ordner mit Umlauten (→ „Laden beim Start“, „Drei Binärdateien“). Fertig: rot.
- [ ] 6.10 `loadAll()` umsetzen. Fertig: grün.
- [ ] 6.11 Test schreiben: falsche Kennung, Version, Textlänge und Prüfsumme (→ „Prüfung beim Laden“). Fertig: rot.
- [ ] 6.12 Prüfungen beim Laden umsetzen. Fertig: grün, Dateien unverändert.

## 7. Abschluss

- [ ] 7.1 Pull Request öffnen. Fertig: alle Prüfungen auf macOS und Windows grün, Abdeckung jeweils mindestens 80 %.
