# Design

## Context

Motivation: siehe proposal.md, „Why“. `libs/core/` enthält bisher nur den Version-Platzhalter. Konventionen aus dem Repo: Header in `libs/core/include/bib/`, Quellen in `libs/core/src/bib/`, Namespace `bib`, Dateien in PascalCase, Tests als `<Name>Test.cpp`, Einrückung 4 Leerzeichen.

## Goals / Non-Goals

**Goals:** Datensätze, Eingabeprüfung und Speicherung, die ohne Qt und ohne Oberfläche testbar sind.

**Non-Goals:** Umrechnung alter Dateiversionen, Reparatur beschädigter Dateien.

## Decisions

**Keine Klassenhierarchie.** `Book`, `Member` und `Transaction` haben keine gemeinsame Basisklasse, weil sie kein gemeinsames Verhalten haben.

**`class` bei Invariante, sonst `struct`** (C++ Core Guidelines, C.2). Klassen haben private Felder und Lesefunktionen mit dem Namen des Felds, z. B. `title()`.

| Typ | Art | Grund |
|---|---|---|
| `Book` | `class` | `borrowerId` ändert sich nur über `lendTo` und `markReturned`, `status()` wird daraus berechnet, `searchKey` passt zu Titel, Autor und ISBN |
| `Member` | `class` | `searchKey` passt zu Vorname, Nachname und E-Mail |
| `Result<T>` | `class` | `value` ist genau dann gesetzt, wenn `code` gleich `Ok` ist |
| `DailyReport` | `class` | die Anzahlen passen zur Liste der Vorgänge |
| `Transaction` | `struct` | Felder hängen nicht voneinander ab |
| `BookInput`, `MemberInput` | `struct` | rohe, ungeprüfte Texte |
| `FieldError` | `struct` | zwei unabhängige Texte |

Feldregeln wie „Titel nicht leer“ prüft weiterhin nur der `Validator`: Er sammelt alle Fehler und kennt das aktuelle Jahr. Alternative: Prüfung im Konstruktor. Verworfen, weil dieselben Regeln dann doppelt vorhanden wären.

**`std::vector` je Datenspeicher.** Eine Datei wird als Ganzes gelesen und geschrieben: Laden und Speichern sind O(n), das Anhängen beim Laden O(1) amortisiert. Die Dateien liegen nach ID sortiert vor, damit später die binäre Suche in O(log n) möglich ist. `std::map` und `std::unordered_map` sind laut Konzept verworfen.

**Bereinigung in fester Reihenfolge:** erst Steuerzeichen, dann Leerzeichen am Rand, dann Bindestriche der ISBN. Andersherum könnten Leerzeichen übrig bleiben, die durch Steuerzeichen verdeckt waren. Aufwand O(m) je Text der Länge m.

**Prüfziffern:** ein Durchlauf über höchstens 13 Stellen, also konstanter Aufwand.

**Texte für die Suche mit utf8proc.** `searchKey` entsteht mit `utf8proc_map` und den Optionen `UTF8PROC_CASEFOLD | UTF8PROC_COMPOSE | UTF8PROC_STABLE`: Case Folding macht Groß- und Kleinschreibung gleich und „ß“ zu „ss“, danach werden zerlegte Zeichen zusammengesetzt (NFC). Der Suchbegriff MUST später dieselbe Umwandlung durchlaufen, sonst passen beide nicht zusammen. Gespeichert und angezeigt wird immer der ursprüngliche Text.
- Eigene Funktion in `bib_core` als einzige Stelle, die utf8proc aufruft. Sie gibt den von der Bibliothek angelegten Speicher auch bei Ausnahmen frei (C++ Core Guidelines, R.1).
- Ungültiges UTF-8 lehnt utf8proc ab. Die Funktion liefert den Text dann unverändert, damit ein einzelner Text weder Laden noch Suche verhindert.
- Einbindung per FetchContent mit fester Version 2.12.0, wie bei GoogleTest, daher auf macOS und Windows gleich.
- Alternativen: selbst geschriebene Umwandlung (nur wenige Buchstaben), uni-algo (letzte Version von 2023), ICU (für diesen Zweck zu groß), `QString` (`bib_core` bleibt ohne Qt).

**CRC32** (reflektiertes Polynom `0xEDB88320`), selbst geschrieben, O(b) für b Bytes. Der Prüfwert `0xCBF43926` legt die Variante eindeutig fest. Alternative: externe Bibliothek, z. B. zlib. Am 01.01.2027 geprüft und verworfen: Gebraucht wird nur eine sehr kleine Funktion, dafür lohnt sich keine weitere Abhängigkeit auf beiden Systemen.

**Zahlen byteweise schreiben** statt den Speicherinhalt einer Struktur zu kopieren. So sind Little-Endian und feste Breite unabhängig von Rechner und Compiler, und Füllbytes gelangen nicht in die Datei.

**Prüfreihenfolge beim Laden:** Kennung, Version, Prüfsumme, dann Datensätze mit Prüfung jeder Textlänge gegen die restlichen Bytes. Eine unbekannte Version wird so erkannt, bevor ihr Aufbau falsch gedeutet wird. Vor dem Anlegen von Speicher wird jede Länge geprüft.

**Absturzsicheres Ersetzen:** Die temporäre Datei liegt im selben Ordner, danach folgt `std::filesystem::rename`. Innerhalb eines Dateisystems ersetzt das die alte Datei in einem Schritt. Vor dem Umbenennen sind alle Dateien geschlossen. Jeder Fehler beim Umbenennen wird zu `StorageError`, die temporäre Datei wird dann entfernt.

**Pfade als `std::filesystem::path`:** `BinaryStorage` erhält den Ordner in diesem Typ, die App wandelt den Qt-Pfad direkt um. Alternative: `std::string`. Verworfen, weil Umlaute im Benutzernamen unter Windows sonst falsch gedeutet werden können.

**Dateien immer binär öffnen** (`std::ios::binary`), beim Lesen und beim Schreiben. So sind die Dateien auf macOS und Windows Byte für Byte gleich.

**Version-Platzhalter entfernen:** erst nachdem die erste echte Quelle in `bib_core` liegt, sonst hätte das Target keine Quellen.

## Risks / Trade-offs

- [Jedes Speichern schreibt die ganze Datei, O(n)] → bei der erwarteten Menge vertretbar, Nachweis im Lasttest (Schritt 5).
- [Gültige Prüfsumme, aber widersprüchlicher Inhalt, z. B. Status passt nicht zu `borrowerId`] → das Konzept verlangt dafür keine Prüfung. Beim Laden zählt `borrowerId`, `Book` leitet den Status daraus ab. Nur selbst geschriebene Dateien haben eine gültige Prüfsumme.
- [macOS kann Umlaute zerlegt liefern (Buchstabe + Trema)] → solche Texte bleiben beim Speichern gleich, für die Suche setzt utf8proc sie zusammen.
- [Konfigurieren braucht Internet, auch ohne Tests] → utf8proc wird nur beim ersten Konfigurieren eines Build-Ordners geladen.

- [Ohne `std::ios::binary` schreibt Windows das Byte 10 als zwei Bytes, die Datei wäre beschädigt] → eigener Test mit einem Text von 10 Byte Länge.
- [Windows kann eine Datei meist nicht ersetzen, solange sie ein anderes Programm geöffnet hat, z. B. ein Virenscanner] → Ergebnis `StorageError`, die alte Datei bleibt erhalten.
- [`std::chrono::current_zone()` fehlt in der Standardbibliothek von Apple Clang] → das aktuelle Jahr in Ortszeit (OE-2.6) auf anderem Weg bestimmen, auf beiden Systemen getestet.

## Offene Entscheidungen

Stand 25.12.2026: Alle Empfehlungen sind bestätigt. Am 28.12.2026 Meldungstexte bestätigt (OE-2.3, OE-2.10) und für Windows ergänzt: OE-2.9 entschieden, OE-2.11 neu begründet. Am 29.12.2026 OE-2.7 geändert: externe Bibliotheken sind erlaubt, die Umwandlung übernimmt utf8proc.

| Nr. | Frage | Entscheidung |
|---|---|---|
| OE-2.1 | `Result<T>` soll die Felder `code` und `message` und zugleich Funktionen `code()` und `message()` haben. In C++ geht das unter gleichem Namen nicht. | Alle Felder sind privat und enden auf `_`, gelesen wird über Funktionen: `code()` und `message()` wie im Konzept, dazu `value()` und `fieldErrors()` |
| OE-2.2 | Die nächste freie ID steht im Dateikopf, `saveBooks(list)` erhält aber nur die Liste. Wie kommt sie in den Speicher und zurück? | Zusätzlicher Parameter `nextId` beim Speichern, `loadAll()` liefert sie mit. Das weicht von der Signatur im Konzept ab. |
| OE-2.3 | Meldungstexte fehlen für: leere Felder außer Titel, zu lange Texte, „X“ an falscher Stelle, falsches Präfix im Feld Ausweis-Nr., ungültige oder 0 als ID, ungültiges Datum, zu langer Suchbegriff. | Texte bestätigt, siehe `input-validation`, „Feldmeldungen“ |
| OE-2.4 | Zählt „Zeichen“ bei Höchstlängen Unicode-Zeichen oder Bytes? „Ä“ hat in UTF-8 zwei Bytes. | Unicode-Zeichen (Codepoints) |
| OE-2.5 | Welche Funktion prüft Datum und Suchbegriff? Der `Validator` hat laut Konzept keine dafür. | Prüfung in `LibraryService` (Schritt 3), Regel bleibt hier festgelegt |
| OE-2.6 | Woher kennt der `Validator` das aktuelle Jahr, damit Grenzwerte dauerhaft testbar sind, und in welcher Zeitzone? | `Validator` erhält beim Erzeugen eine Uhr (dieselbe wie `LibraryService`, OE-3.11), Ortszeit. Die Signaturen bleiben wie im Konzept. |
| OE-2.7 | Welche Buchstaben werden neben A–Z für `searchKey` umgewandelt: nur Ä, Ö, Ü oder auch É, Å usw.? | Alle Buchstaben, per Case Folding mit utf8proc. „ß“ und „ss“ gelten als gleich, ebenso zusammengesetzte und zerlegte Umlaute. (Bis 29.12.2026: nur Ä, Ö, Ü) |
| OE-2.8 | Trennzeichen zwischen den Teilen von `searchKey`? Ohne Trennung findet die Suche Treffer über Feldgrenzen hinweg. | Zeilenumbruch, kommt nach der Bereinigung in keinem Feld vor |
| OE-2.9 | Wo liegt `daten/`? Ein per Finder gestartetes Bundle hat „/“ als Arbeitsordner, ein relativer Pfad scheitert dort. Wer legt den Ordner an? | Ordner wird `BinaryStorage` übergeben und beim ersten Speichern angelegt. Ort: `AppLocalDataLocation` von Qt, Unterordner `daten/`. macOS: `~/Library/Application Support/Bibliotheksverwaltung/daten/`, Windows: `C:\Users\<Name>\AppData\Local\Bibliotheksverwaltung\daten\`. Der Ordner ist für den Benutzer beschreibbar, der Programmordner ist es nicht sicher. |
| OE-2.10 | I6 verlangt bei unbekannter Version einen Hinweis auf die Version, der feste Text zu `CorruptFile` enthält keinen. | Text um einen Satz zur Version ergänzt, siehe `input-validation`, „Meldungen zu Dateifehlern“ |
| OE-2.11 | I8 erwartet bei schreibgeschützter Datei `StorageError`. Beim Ersetzen per Umbenennen zählt unter macOS aber das Recht am Ordner, das Speichern würde gelingen. Windows verweigert es dagegen. | Schreibrecht der Zieldatei vor dem Ersetzen prüfen, damit beide Systeme `StorageError` liefern |
| OE-2.12 | Woher kommt der Speicherzeitpunkt nach einem Neustart (E11)? Er steht nicht im Dateiformat. | Änderungszeit der Dateien, die jüngste zählt |
| OE-2.13 | Name der Testvariante von `IStorage`, die Schreibfehler simuliert? | `FailingStorage` |
| OE-2.14 | Wird ein kleines „x“ als Prüfziffer einer ISBN-10 akzeptiert? | Ja, gespeichert wird „X“ |
| OE-2.15 | Anzeige von IDs mit mehr Stellen (ab 100000 bzw. 10000)? | 5 bzw. 4 Ziffern als Mindestbreite |
| OE-2.16 | Wie werden Bücher und Personen geändert, ohne dass `searchKey` veraltet? | Eine Funktion für alle bearbeitbaren Felder: `Book::edit(isbn, title, author, year)` und `Member::edit(firstName, lastName, email)`. Sie erzeugt `searchKey` neu. `id` und `borrowerId` bleiben gleich. Verworfen: eine Funktion je Feld (jede müsste an `searchKey` denken), neues Objekt anlegen (`borrowerId` ginge verloren). |
