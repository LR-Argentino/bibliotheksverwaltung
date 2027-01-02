# Tasks

**Lernmodus (gilt für /opsx:apply):** Die KI erklärt den Task, schlägt Testfälle vor und prüft meinen Code (Review). Produktivcode schreibt sie nur, wenn ich ausdrücklich darum bitte, und erklärt ihn dann Zeile für Zeile. Wird ein Fehler gefunden, entsteht zuerst ein Test, der ihn nachweist, dann die Behebung.

**Fertig-Kriterium:** „rot“ = der Test läuft (oder kompiliert nur wegen des fehlenden Codes nicht) und scheitert aus dem erwarteten Grund. „grün“ = der Test und alle vorherigen Tests bestehen.

## 1. Vorbereitung

- [x] 1.1 Text für das Löschen einer Person bestätigen oder ändern (OE-4.6) und in die Spec übernehmen. Fertig: kein Vorschlag mehr offen.
- [x] 1.2 Feature-Branch `add-desktop-ui` anlegen. Fertig: `git branch --show-current` zeigt ihn.
- [x] 1.3 Testprogramm so einrichten, dass es die Fensterklassen erreicht (OE-4.11). Fertig: ein leerer Test baut und läuft ohne Bildschirm.

## 2. Tabellen

- [x] 2.1 Test schreiben: `setItems(list)` und `itemAt(row)` von `BookTableModel`, Umlaute in der Anzeige (→ „Tabellenmodelle“). Fertig: rot.
- [x] 2.2 Umwandlung `std::string`/`QString` und `BookTableModel` umsetzen. Fertig: grün.
- [x] 2.3 Test schreiben: `MemberTableModel` und `TransactionTableModel` (→ „Tabellenmodelle“). Fertig: rot.
- [x] 2.4 Beide Modelle umsetzen. Fertig: grün.
- [x] 2.5 Test schreiben: nach Spalte sortieren und Zeile auswählen (→ „Nach Spalte sortieren“). Fertig: rot.
- [x] 2.6 Sortierung anbinden. Fertig: grün.

## 3. Hauptfenster

- [x] 3.1 Test schreiben: vier Einträge, Startansicht, Wechsel der Ansicht, Speicherzeitpunkt, „Noch nicht gespeichert“ (→ „Hauptfenster“, „Vier Ansichten“). Fertig: rot.
- [x] 3.2 Navigationsleiste und `showView(view)` umsetzen. Fertig: Tests zur Navigation grün.
- [x] 3.3 `updateStatusBar(lastSaved)` umsetzen. Fertig: grün.
- [x] 3.4 Test schreiben: Start mit beschädigter Datei (→ „Beschädigte Datei beim Start“). Fertig: rot.
- [x] 3.5 Laden beim Start und Dialog mit „Beenden“ umsetzen. Fertig: grün, Datei unverändert.

## 4. Dialoge

- [x] 4.1 Test schreiben: Jahresgrenzen, ISBN-Zeichen, Höchstlängen, ID nicht änderbar (→ „Erscheinungsjahr als Zahlenfeld“, „ISBN-Feld“, „Höchstlängen der Felder“, „IDs nur anzeigen“). Fertig: rot.
- [x] 4.2 Felder von `BookDialog` umsetzen. Fertig: grün.
- [x] 4.3 Test schreiben: Feldfehler markiert, „Speichern“ gesperrt und freigegeben (→ „Feldfehler anzeigen“, „Speichern sperren“). Fertig: rot.
- [x] 4.4 `validateFields()`, `markInvalid(field, message)` und `input()` umsetzen. Fertig: grün.
- [x] 4.5 Test schreiben: `MemberDialog` anlegen und bearbeiten (→ „Dialoge zum Anlegen und Bearbeiten“). Fertig: rot.
- [x] 4.6 `MemberDialog` umsetzen. Fertig: grün.

## 5. Ansicht Bücher

- [x] 5.1 Test schreiben: Suche und Statusfilter (→ „Suchen und filtern“). Fertig: rot.
- [x] 5.2 Tabelle, `onSearchChanged(text)` und `onFilterChanged(status)` umsetzen. Fertig: grün.
- [x] 5.3 Test schreiben: Detailspalte eines ausgeliehenen Buchs (→ „Ausgeliehenes Buch auswählen“). Fertig: rot.
- [x] 5.4 Detailspalte umsetzen. Fertig: grün.
- [x] 5.5 Test schreiben: anlegen, bearbeiten, löschen mit und ohne Bestätigung, Regelverstoß als Dialog (→ „Buch anlegen, bearbeiten, löschen“, „Löschen bestätigen“, „Regelverstöße anzeigen“). Fertig: rot.
- [x] 5.6 `onAdd()`, `onEdit()` und `onDelete()` umsetzen. Fertig: grün.

## 6. Ansicht Ausleihende

- [x] 6.1 Test schreiben: Suche und Detailspalte mit Büchern (→ „Person suchen“, „Person auswählen“). Fertig: rot.
- [x] 6.2 Tabelle, Suche und Detailspalte umsetzen. Fertig: grün.
- [x] 6.3 Test schreiben: anlegen, bearbeiten, löschen (→ „Person anlegen, bearbeiten, löschen“). Fertig: rot.
- [x] 6.4 `onAdd()`, `onEdit()` und `onDelete()` umsetzen. Fertig: grün.

## 7. Ansicht Ausleihe und Rückgabe

- [x] 7.1 Test schreiben: erlaubte Zeichen und falsches Präfix (→ „ID-Felder“). Fertig: rot.
- [x] 7.2 ID-Felder und `onInputChanged()` umsetzen. Fertig: grün.
- [x] 7.3 Test schreiben: Name, Titel und Status vor dem Buchen (→ „Kontrollanzeige“). Fertig: rot.
- [x] 7.4 `showPreview()` umsetzen. Fertig: grün.
- [x] 7.5 Test schreiben: Ausleihe, Rückgabe und Tagesliste (→ „Ansicht Ausleihe und Rückgabe“, „Vorgänge des aktuellen Tages“). Fertig: rot.
- [x] 7.6 `onLend()`, `onReturn()` und die Tagesliste umsetzen. Fertig: grün.

## 8. Ansicht Tagesbericht

- [x] 8.1 Test schreiben: Datum wählen, morgiges Datum, Anzahlen und Vorgänge (→ „Ansicht Tagesbericht“, „Datumsauswahl“). Fertig: rot.
- [x] 8.2 `onDateChanged(date)` und `showReport(report)` umsetzen. Fertig: grün.

## 9. Gestaltung

- [x] 9.1 Farben aus dem Mockup in die Spec übernehmen (→ „Farben“, „Symbole und Fenstertitel“). Fertig: Spec gültig.
- [x] 9.2 Test schreiben: helle Farben, Knöpfe, Schilder, Symbole, Fenstertitel. Fertig: rot.
- [x] 9.3 Farben, Stylesheet, Schilder und Symbole umsetzen. Fertig: grün.

## 10. Abschluss

- [x] 10.1 Alle Ansichten und Dialoge mit dem Mockup vergleichen (→ „Vergleich mit dem Mockup“). Fertig: Abweichungen behoben oder begründet.
- [x] 10.2 Eine Person ohne Einweisung ein Buch anlegen und ausleihen lassen (→ „Erste Benutzung“). Fertig: Beobachtungen notiert. Ergebnis der manuellen Kontrolle am 02.01.2027: keine Auffälligkeiten.
- [x] 10.3 Pull Request öffnen. Fertig: alle Prüfungen grün.
