# Design

## Context

Motivation: siehe proposal.md, „Why“. Aus Schritt 2 stehen Datensätze, `Validator`, `IdFormat`, `Result<T>` und `IStorage` bereit. Alles liegt in `bib_core` und bleibt frei von Qt.

## Goals / Non-Goals

**Goals:** Alle Anwendungsfälle sind über `LibraryService` ohne Oberfläche und ohne Dateien testbar.

**Non-Goals:** Zugriff aus mehreren Threads, Änderungen am Dateiformat.

## Decisions

**`std::vector` statt Baum oder Hashtabelle.** IDs werden aufsteigend vergeben, daher hält reines Anhängen die Sortierung.

| Operation | Verfahren | Komplexität |
|---|---|---|
| ID-Suche | `std::lower_bound` | O(log n) |
| Anlegen | Anhängen | O(1) amortisiert |
| Löschen | binäre Suche, dann `erase` | O(n) |
| Textsuche | Teilwortvergleich über `searchKey` | O(n·m) |
| Statusfilter | im selben Durchlauf | O(n) |
| Vorgänge eines Tages | `std::lower_bound` / `std::upper_bound`, Zählen | O(log n + k) |
| Ausleihen einer Person | Durchlauf über `borrowerId` | O(n) |
| Letzte Ausleihe | Rückwärtssuche | O(n) im schlechtesten Fall, bei jüngeren Ausleihen kürzer |

`std::map` und `std::unordered_map` brächten mehr Speicherbedarf und verstreute Daten. Die Textsuche müsste trotzdem alles durchlaufen. Invertierter Index, Trigramm-Index und Suffix-Array lohnen sich bei einigen tausend Büchern nicht und müssten bei jeder Änderung gepflegt werden.

**`LibraryService` erhält `IStorage` von außen.** So laufen Unit-Tests mit `MemoryStorage` und Fehlertests mit der fehlerhaften Variante.

**Rücknahme:** Vor der Änderung werden die betroffenen Datensätze gemerkt und bei `StorageError` oder einer Ausnahme zurückgesetzt. Alternative: Kopie des gesamten Bestands. Verworfen, weil jede Änderung dann O(n) zusätzlich kostet.

**Eine Stelle zum Abfangen von Ausnahmen** statt eines eigenen Blocks je Funktion, damit kein Anwendungsfall vergessen wird.

## Risks / Trade-offs

- [Rückwärtssuche läuft bei lange zurückliegender Ausleihe über viele Vorgänge] → bei 50 000 Vorgängen unkritisch, Nachweis im Lasttest.
- [Wird die Systemuhr zurückgestellt, sind Vorgänge nicht mehr nach Zeit sortiert und die binäre Suche nach Tagen wird falsch] → siehe OE-3.3.

## Offene Entscheidungen

Stand 25.12.2026: Alle Empfehlungen sind bestätigt.

| Nr. | Frage | Entscheidung |
|---|---|---|
| OE-3.1 | Eine Ausleihe ändert `buecher.dat` und `vorgaenge.dat`. Was gilt, wenn die erste Datei gespeichert ist und die zweite scheitert? Das Konzept verlangt gleiche Speicher und Dateien. | Im Fehlerfall die erste Datei mit dem alten Stand erneut schreiben. Restrisiko: Absturz genau zwischen beiden Schritten. |
| OE-3.2 | Gilt für Tagesgrenzen und angezeigte Daten Ortszeit oder UTC? Gespeichert wird UTC. | Ortszeit |
| OE-3.3 | Wie gehen wir mit einer zurückgestellten Systemuhr um? | Zeitpunkt mindestens so groß wie der des letzten Vorgangs setzen |
| OE-3.4 | Wie wird die Protokollierung eingeschaltet (im Konzept offen)? | Umgebungsvariable `BIB_LOG=1` beim Start |
| OE-3.5 | Name, Ort und Zeilenformat der Logdatei? | `protokoll.log` neben dem Ordner `daten/`, eine Textzeile je Aufruf mit Aufruf, Trefferzahl und Laufzeit |
| OE-3.6 | Der `Logger` protokolliert laut Konzept nur Suche und Tagesbericht. Der Lasttest soll seine Zeiten auch für Laden und Speichern nutzen. | Laden und Speichern ebenfalls protokollieren, als Trefferzahl gilt die Anzahl der Datensätze |
| OE-3.7 | Welche Funktion lädt beim Start und meldet `CorruptFile` an die Oberfläche? `LibraryService` hat laut Konzept keine dafür. | Zusätzliche Funktion `load()` mit `Result` |
| OE-3.8 | Wie drückt `searchBooks(query, status)` „alle“ aus? `BookStatus` kennt nur zwei Werte. | `std::optional<BookStatus>` |
| OE-3.9 | Trifft die Suche nach „1042“ nur die Buch-ID oder auch ISBNs, die „1042“ enthalten? Findet „978-3“ mit Bindestrich die ohne Bindestriche gespeicherte ISBN? | Beides treffen. Bindestriche für den ISBN-Vergleich entfernen. |
| OE-3.10 | Wortlaut zu `HasOpenLoans` bei genau einem Buch („1 ausgeliehene Bücher“)? | „hat noch 1 ausgeliehenes Buch“, Rest gleich |
| OE-3.11 | Woher nimmt `LibraryService` die aktuelle Zeit, damit 23:59:59 und 00:00:00 testbar sind? | Uhr von außen übergeben, dieselbe für `Validator` |
| OE-3.12 | Soll die Personensuche den vollen Namen („Lena Hoffmann“) finden? Nach OE-2.8 trennt ein Zeilenumbruch Vor- und Nachname, dadurch gibt es keinen Treffer. | Ja. Im `searchKey` einer Person steht zwischen Vor- und Nachname ein Leerzeichen, vor der E-Mail weiterhin ein Zeilenumbruch. Ergänzt OE-2.8, Bücher bleiben unverändert. (Entschieden am 01.01.2027) |
| OE-3.13 | Was liefern `lendBook` und `returnBook` bei Erfolg? | `Result<Transaction>` mit dem gebuchten Vorgang. Er enthält Titel, Name und den tatsächlich gebuchten Zeitpunkt. (Entschieden am 01.01.2027) |
| OE-3.14 | Woher kennt `lastSaved()` nach einem Neustart die Änderungszeit der Dateien? | `LibraryData` erhält das Feld `lastSaved`, `BinaryStorage::loadAll()` füllt es. Ohne Dateien ist es leer. (Umgesetzt am 01.01.2027) |
| OE-3.15 | Was liefert `lendBook` bei widersprüchlichem Bestand (verliehenes Buch ohne Ausleihvorgang, möglich durch das Restrisiko aus OE-3.1)? | `InternalError`, die Rückgabe bleibt möglich. (Umgesetzt am 01.01.2027) |
| OE-3.16 | Wie nehmen die Repositories eine Änderung zurück, ohne den Bestand zu kopieren? | `undoAdd()` nimmt das letzte Anlegen samt ID zurück, `restore(...)` fügt einen gelöschten Datensatz wieder ein. Vorgänge bleiben unveränderlich: `undoAdd()` gilt nur für einen Vorgang, der nicht gespeichert werden konnte. (Umgesetzt am 01.01.2027) |

Aus OE-4.2 und OE-4.3 kommen in `LibraryService` hinzu: `validateBook(input)`, `validateMember(input)`, `findBook(id)` und `findMember(id)`.
