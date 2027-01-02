# Design

## Context

Motivation: siehe proposal.md, „Why“. `libs/app/` enthält bisher nur `main.cpp` mit einem leeren `QMainWindow`. Aus Schritt 3 steht `LibraryService` als einzige Schnittstelle zur Anwendungslogik bereit.

## Goals / Non-Goals

**Goals:** Eine dünne Oberfläche. Jede Ansicht nimmt Eingaben entgegen, ruft `LibraryService` auf und zeigt Ergebnis oder Meldung.

**Non-Goals:** Eigene Prüf- oder Suchlogik in der Oberfläche, Übersetzung in andere Sprachen.

## Decisions

**Umwandlung zwischen `std::string` und `QString` an einer Stelle in `libs/app/`**, immer als UTF-8. So bleibt `bib_core` frei von Qt und Umlaute gehen nicht verloren.

**Ansichten in einem `QStackedWidget`.** `showView(view)` wechselt nur die sichtbare Seite, Eingaben bleiben beim Wechsel erhalten. Alternative: Ansichten jeweils neu erzeugen. Verworfen, weil Suchbegriff und Auswahl verloren gingen.

**Tabellenmodelle auf Basis von `QAbstractTableModel`, Sortierung über `QSortFilterProxyModel`.** Zugriff auf eine Zeile ist O(1), Sortieren O(n log n) durch Qt. Die ausgewählte Zeile muss vor `itemAt(row)` auf die Zeile im Modell umgerechnet werden. Alternative: `QTableWidget`. Verworfen, weil es je Zelle ein Objekt anlegt.

**Suche und Filter laufen über `searchBooks` und `searchMembers`**, nicht über den Proxy. Sonst gäbe es zwei Suchlogiken mit unterschiedlichem Verhalten bei Umlauten. Aufwand O(n·m) je Eingabe.

**Feldprüfung im Dialog nutzt die Regeln aus `bib_core`**, keine Kopie in der Oberfläche (über `LibraryService`, OE-4.2). Eingabehilfen wie Zahlenfeld und Eingabemasken verhindern nur offensichtliche Fehler.

**Meldungstexte kommen aus `Result` und `FieldError`.** Die Oberfläche formuliert keine eigenen Fehlertexte.

## Risks / Trade-offs

- [Die Höchstlänge eines Qt-Textfelds zählt anders als die Regel, z. B. bei Emojis] → maßgeblich bleibt die Prüfung in `bib_core`.
- [Modale Dialoge blockieren automatische Tests] → Tests schließen den Dialog zeitgesteuert.

## Offene Entscheidungen

Stand 25.12.2026: Alle Empfehlungen sind bestätigt. Der Text für Personen (OE-4.6) und die Gestaltung (OE-4.12 bis OE-4.16) kamen am 02.01.2027 dazu.

| Nr. | Frage | Entscheidung |
|---|---|---|
| OE-4.1 | Das Mockup zeigt Elemente, die im Konzept nicht stehen: Menüs „Datei“ und „Hilfe“, Kasten „Heute“ mit Tageszahlen, „Stadtbücherei“, Bestandszahlen unter den Überschriften, Trefferzahl und Dateiname in der Statusleiste, Link „Zum Tagesbericht“, Spalte „Ausgeliehene Bücher“ in der Personentabelle, Hinweiskasten in den Dialogen. Was davon wird gebaut? | Nur was im Konzept steht |
| OE-4.2 | Die Dialoge prüfen Felder vor dem Speichern, die Oberfläche darf aber nur `LibraryService` nutzen, und der hat keine reine Prüffunktion. | Zusätzliche Prüffunktionen `validateBook(input)` und `validateMember(input)` in `LibraryService` (Schritt 3) |
| OE-4.3 | Die Kontrollanzeige braucht ein einzelnes Buch bzw. eine Person zur ID. `LibraryService` hat dafür keine Funktion, und die Suche kann mehrere Treffer liefern. | Zusätzliche Funktionen `findBook(id)` und `findMember(id)` in `LibraryService` (Schritt 3) |
| OE-4.4 | Welche ID zeigt der Dialog beim Anlegen? Das Mockup zeigt die nächste freie (A-0245), `LibraryService` liefert sie nicht. | Text „Wird automatisch vergeben.“ aus dem Mockup statt einer Nummer |
| OE-4.5 | Das Mockup verwendet andere Texte als das Konzept: ISBN-Prüfziffer, Erscheinungsjahr, beschädigte Datei. | Texte aus dem Konzept |
| OE-4.6 | Wortlaut der Bestätigung beim Löschen? Das Konzept nennt keinen, das Mockup nur einen für Bücher. | Text aus dem Mockup für Bücher, für Personen ein gleich aufgebauter Text. Beide stehen in der Spec unter „Löschen bestätigen“ |
| OE-4.7 | Welche Ansicht erscheint beim Start? | „Ausleihe & Rückgabe“, erster Eintrag im Mockup |
| OE-4.8 | Was zeigt die Statusleiste, bevor je gespeichert wurde? | „Noch nicht gespeichert“ |
| OE-4.9 | Das Mockup nutzt die Schrift Inter. Mitliefern oder Systemschrift? | Systemschrift, keine zusätzliche Datei |
| OE-4.10 | Regel „erst der Test“: Womit wird die Oberfläche in diesem Schritt getestet? Das Konzept sieht Qt Test nur für End-to-End-Tests vor. | Qt Test im Programm `e2e_tests`, E1–E13 folgen in Schritt 5 |
| OE-4.11 | Wie erreichen die Tests die Fensterklassen? Eine App lässt sich nicht als Bibliothek einbinden. | Quellen aus `libs/app/src/bib/app/` zusätzlich in das Testprogramm übersetzen, kein weiteres Target |
| OE-4.12 | Das Mockup zeigt nur ein helles Design. Wie sieht das Programm im dunklen Modus des Betriebssystems aus, und wie gleichen sich macOS und Windows? | Immer hell, auf beiden Systemen mit dem Qt-Stil „Fusion“. Farben stehen an einer Stelle (`Colors.hpp`), die Gestaltung in einem Stylesheet für das ganze Programm (`Theme.cpp`) |
| OE-4.13 | Das Mockup zeigt ISBNs mit Bindestrichen, gespeichert sind nur Ziffern. | Ohne Bindestriche. Ihre Stellen hängen von Land und Verlag ab und bräuchten eine eigene, zu pflegende Tabelle |
| OE-4.14 | Das Mockup enthält Symbole als SVG. Qt liest SVG nur mit einem zusätzlichen Modul. | Symbole mit `QPainter` zeichnen, keine neue Abhängigkeit. Ausnahme: die Pfeile in Auswahlliste, Jahr und Datum. Ein Stylesheet lädt sie nur aus Bilddateien, sie liegen als PNG in `libs/app/data/` |
| OE-4.15 | Der Vergleich mit dem Mockup (Task 10.1) zeigt zwei Elemente, die weder im Konzept noch in OE-4.1 stehen: Pfeilsymbole neben „Ausleihen“ und „Rückgabe“ sowie ein erklärender Satz unter „Ausleihe & Rückgabe“ und „Tagesbericht“. Werden sie gebaut? | Nein. Sie stehen nur im Mockup, die Überschriften und Beschriftungen nennen den Zweck schon |
| OE-4.16 | Der Vergleich mit dem Mockup (Task 10.1) zeigt kleine Unterschiede: Die Beschriftungen „Status“, „Datum“ und die in den Dialogen haben `#1D2330` statt `#4A5466`. Die Felder für Jahr und Datum sind 41 statt 36 Pixel hoch. Der Name in „Ausgeliehen an …“ ist nicht fett. Die Bücher einer Person sind nach Buch-ID statt nach Ausleihdatum sortiert. Über „Ausgeliehene Bücher“ fehlt die Trennlinie. Werden sie angeglichen? | Nein. Bei der manuellen Kontrolle am 02.01.2027 akzeptiert, Anordnung und Bedienung stimmen |
