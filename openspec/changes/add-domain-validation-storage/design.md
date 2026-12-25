# Design

## Context

Motivation: siehe proposal.md, „Why“. `core/` enthält bisher nur den Version-Platzhalter. Konventionen aus dem Repo: Header flach in `core/include/bib/`, Quellen in `core/src/`, Namespace `bib`, Dateien in PascalCase, Tests als `<Name>Test.cpp`, Einrückung 4 Leerzeichen.

## Goals / Non-Goals

**Goals:** Datensätze, Eingabeprüfung und Speicherung, die ohne Qt und ohne Oberfläche testbar sind.

**Non-Goals:** Umrechnung alter Dateiversionen, Reparatur beschädigter Dateien.

## Decisions

**Einfache Strukturen statt Klassenhierarchie.** `Book`, `Member` und `Transaction` sind Datensätze ohne gemeinsame Basisklasse, weil sie kein gemeinsames Verhalten haben.

**`std::vector` je Datenspeicher.** Eine Datei wird als Ganzes gelesen und geschrieben: Laden und Speichern sind O(n), das Anhängen beim Laden O(1) amortisiert. Die Dateien liegen nach ID sortiert vor, damit später die binäre Suche in O(log n) möglich ist. `std::map` und `std::unordered_map` sind laut Konzept verworfen.

**Bereinigung in fester Reihenfolge:** erst Steuerzeichen, dann Leerzeichen am Rand, dann Bindestriche der ISBN. Andersherum könnten Leerzeichen übrig bleiben, die durch Steuerzeichen verdeckt waren. Aufwand O(m) je Text der Länge m.

**Prüfziffern:** ein Durchlauf über höchstens 13 Stellen, also konstanter Aufwand.

**CRC32** (reflektiertes Polynom `0xEDB88320`), selbst geschrieben, O(b) für b Bytes. Der Prüfwert `0xCBF43926` legt die Variante eindeutig fest. Alternative: externe Bibliothek. Verworfen, weil keine zusätzlichen Bibliotheken erlaubt sind.

**Zahlen byteweise schreiben** statt den Speicherinhalt einer Struktur zu kopieren. So sind Little-Endian und feste Breite unabhängig von Rechner und Compiler, und Füllbytes gelangen nicht in die Datei.

**Prüfreihenfolge beim Laden:** Kennung, Version, Prüfsumme, dann Datensätze mit Prüfung jeder Textlänge gegen die restlichen Bytes. Eine unbekannte Version wird so erkannt, bevor ihr Aufbau falsch gedeutet wird. Vor dem Anlegen von Speicher wird jede Länge geprüft.

**Absturzsicheres Ersetzen:** Die temporäre Datei liegt im selben Ordner, danach folgt `std::filesystem::rename`. Innerhalb eines Dateisystems ersetzt das die alte Datei in einem Schritt.

**Version-Platzhalter entfernen:** erst nachdem die erste echte Quelle in `bib_core` liegt, sonst hätte das Target keine Quellen.

## Risks / Trade-offs

- [Jedes Speichern schreibt die ganze Datei, O(n)] → bei der erwarteten Menge vertretbar, Nachweis im Lasttest (Schritt 5).
- [Gültige Prüfsumme, aber widersprüchlicher Inhalt, z. B. Status passt nicht zu `borrowerId`] → das Konzept verlangt dafür keine Prüfung. Nur selbst geschriebene Dateien haben eine gültige Prüfsumme.
- [macOS kann Umlaute zerlegt liefern (Buchstabe + Trema)] → solche Texte bleiben beim Speichern gleich, können aber die Suche verfehlen.

## Offene Entscheidungen

Stand 25.12.2026: Alle Empfehlungen sind bestätigt. Ausnahme: die Textvorschläge am Ende dieses Abschnitts.

| Nr. | Frage | Entscheidung |
|---|---|---|
| OE-2.1 | `Result<T>` soll die Felder `code` und `message` und zugleich Funktionen `code()` und `message()` haben. In C++ geht das unter gleichem Namen nicht. | Die beiden Felder heißen `code_` und `message_` und sind privat, Funktionen wie im Konzept |
| OE-2.2 | Die nächste freie ID steht im Dateikopf, `saveBooks(list)` erhält aber nur die Liste. Wie kommt sie in den Speicher und zurück? | Zusätzlicher Parameter `nextId` beim Speichern, `loadAll()` liefert sie mit. Das weicht von der Signatur im Konzept ab. |
| OE-2.3 | Meldungstexte fehlen für: leere Felder außer Titel, zu lange Texte, „X“ an falscher Stelle, falsches Präfix im Feld Ausweis-Nr., ungültige oder 0 als ID, ungültiges Datum, zu langer Suchbegriff. | Siehe Textvorschläge unten, noch nicht bestätigt |
| OE-2.4 | Zählt „Zeichen“ bei Höchstlängen Unicode-Zeichen oder Bytes? „Ä“ hat in UTF-8 zwei Bytes. | Unicode-Zeichen (Codepoints) |
| OE-2.5 | Welche Funktion prüft Datum und Suchbegriff? Der `Validator` hat laut Konzept keine dafür. | Prüfung in `LibraryService` (Schritt 3), Regel bleibt hier festgelegt |
| OE-2.6 | Woher kennt der `Validator` das aktuelle Jahr, damit Grenzwerte dauerhaft testbar sind, und in welcher Zeitzone? | `Validator` erhält beim Erzeugen eine Uhr (dieselbe wie `LibraryService`, OE-3.11), Ortszeit. Die Signaturen bleiben wie im Konzept. |
| OE-2.7 | Welche Buchstaben werden neben A–Z für `searchKey` umgewandelt: nur Ä, Ö, Ü oder auch É, Å usw.? | Ä, Ö, Ü |
| OE-2.8 | Trennzeichen zwischen den Teilen von `searchKey`? Ohne Trennung findet die Suche Treffer über Feldgrenzen hinweg. | Zeilenumbruch, kommt nach der Bereinigung in keinem Feld vor |
| OE-2.9 | Wo liegt `daten/`? Ein per Finder gestartetes Bundle hat „/“ als Arbeitsordner, ein relativer Pfad scheitert dort. Wer legt den Ordner an? | Ordner wird `BinaryStorage` übergeben und beim ersten Speichern angelegt. Ort: siehe Vorschlag unten, noch nicht bestätigt |
| OE-2.10 | I6 verlangt bei unbekannter Version einen Hinweis auf die Version, der feste Text zu `CorruptFile` enthält keinen. | Text um einen Satz ergänzen, siehe Textvorschläge unten, noch nicht bestätigt |
| OE-2.11 | I8 erwartet bei schreibgeschützter Datei `StorageError`. Beim Ersetzen per Umbenennen zählt unter macOS aber das Recht am Ordner, das Speichern würde gelingen. | Schreibrecht der Zieldatei vor dem Ersetzen prüfen |
| OE-2.12 | Woher kommt der Speicherzeitpunkt nach einem Neustart (E11)? Er steht nicht im Dateiformat. | Änderungszeit der Dateien, die jüngste zählt |
| OE-2.13 | Name der Testvariante von `IStorage`, die Schreibfehler simuliert? | `FailingStorage` |
| OE-2.14 | Wird ein kleines „x“ als Prüfziffer einer ISBN-10 akzeptiert? | Ja, gespeichert wird „X“ |
| OE-2.15 | Anzeige von IDs mit mehr Stellen (ab 100000 bzw. 10000)? | 5 bzw. 4 Ziffern als Mindestbreite |

### Vorschläge, noch nicht bestätigt

Nach der Bestätigung wandern die Texte in die Specs. Werte in ‚…‘ sowie Dateiname und Versionsnummer sind Platzhalter.

| Fall | Text |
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
| Unbekannte Formatversion (OE-2.10), angehängt an den festen Text | „Die Datei hat die Formatversion 2, unterstützt wird Version 1.“ |

**Ort von `daten/` (OE-2.9):** im Ordner für Programmdaten des Benutzers, unter macOS `~/Library/Application Support/Bibliotheksverwaltung/daten/`. Der Ordner ist immer beschreibbar. Neben dem Programm ist das nicht sicher, weil macOS aus dem Internet geladene Programme an einem schreibgeschützten Ort starten kann. Die App ermittelt den Pfad über Qt und übergibt ihn an `bib_core`.
