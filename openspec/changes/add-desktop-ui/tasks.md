# Tasks

**Lernmodus (gilt für /opsx:apply):** Die KI erklärt den Task, schlägt Testfälle vor und prüft meinen Code (Review). Produktivcode schreibt sie nur, wenn ich ausdrücklich darum bitte, und erklärt ihn dann Zeile für Zeile. Wird ein Fehler gefunden, entsteht zuerst ein Test, der ihn nachweist, dann die Behebung.

**Fertig-Kriterium:** „rot“ = der Test läuft (oder kompiliert nur wegen des fehlenden Codes nicht) und scheitert aus dem erwarteten Grund. „grün“ = der Test und alle vorherigen Tests bestehen.

## 1. Vorbereitung

- [ ] 1.1 Text für das Löschen einer Person bestätigen oder ändern (OE-4.6) und in die Spec übernehmen. Fertig: kein Vorschlag mehr offen.
- [ ] 1.2 Feature-Branch `add-desktop-ui` anlegen. Fertig: `git branch --show-current` zeigt ihn.
- [ ] 1.3 Testprogramm so einrichten, dass es die Fensterklassen erreicht (OE-4.11). Fertig: ein leerer Test baut und läuft ohne Bildschirm.

## 2. Tabellen

- [ ] 2.1 Test schreiben: `setItems(list)` und `itemAt(row)` von `BookTableModel`, Umlaute in der Anzeige (→ „Tabellenmodelle“). Fertig: rot.
- [ ] 2.2 Umwandlung `std::string`/`QString` und `BookTableModel` umsetzen. Fertig: grün.
- [ ] 2.3 Test schreiben: `MemberTableModel` und `TransactionTableModel` (→ „Tabellenmodelle“). Fertig: rot.
- [ ] 2.4 Beide Modelle umsetzen. Fertig: grün.
- [ ] 2.5 Test schreiben: nach Spalte sortieren und Zeile auswählen (→ „Nach Spalte sortieren“). Fertig: rot.
- [ ] 2.6 Sortierung anbinden. Fertig: grün.

## 3. Hauptfenster

- [ ] 3.1 Test schreiben: vier Einträge, Startansicht, Wechsel der Ansicht, Speicherzeitpunkt, „Noch nicht gespeichert“ (→ „Hauptfenster“, „Vier Ansichten“). Fertig: rot.
- [ ] 3.2 Navigationsleiste und `showView(view)` umsetzen. Fertig: Tests zur Navigation grün.
- [ ] 3.3 `updateStatusBar(lastSaved)` umsetzen. Fertig: grün.
- [ ] 3.4 Test schreiben: Start mit beschädigter Datei (→ „Beschädigte Datei beim Start“). Fertig: rot.
- [ ] 3.5 Laden beim Start und Dialog mit „Beenden“ umsetzen. Fertig: grün, Datei unverändert.

## 4. Dialoge

- [ ] 4.1 Test schreiben: Jahresgrenzen, ISBN-Zeichen, Höchstlängen, ID nicht änderbar (→ „Erscheinungsjahr als Zahlenfeld“, „ISBN-Feld“, „Höchstlängen der Felder“, „IDs nur anzeigen“). Fertig: rot.
- [ ] 4.2 Felder von `BookDialog` umsetzen. Fertig: grün.
- [ ] 4.3 Test schreiben: Feldfehler markiert, „Speichern“ gesperrt und freigegeben (→ „Feldfehler anzeigen“, „Speichern sperren“). Fertig: rot.
- [ ] 4.4 `validateFields()`, `markInvalid(field, message)` und `input()` umsetzen. Fertig: grün.
- [ ] 4.5 Test schreiben: `MemberDialog` anlegen und bearbeiten (→ „Dialoge zum Anlegen und Bearbeiten“). Fertig: rot.
- [ ] 4.6 `MemberDialog` umsetzen. Fertig: grün.

## 5. Ansicht Bücher

- [ ] 5.1 Test schreiben: Suche und Statusfilter (→ „Suchen und filtern“). Fertig: rot.
- [ ] 5.2 Tabelle, `onSearchChanged(text)` und `onFilterChanged(status)` umsetzen. Fertig: grün.
- [ ] 5.3 Test schreiben: Detailspalte eines ausgeliehenen Buchs (→ „Ausgeliehenes Buch auswählen“). Fertig: rot.
- [ ] 5.4 Detailspalte umsetzen. Fertig: grün.
- [ ] 5.5 Test schreiben: anlegen, bearbeiten, löschen mit und ohne Bestätigung, Regelverstoß als Dialog (→ „Buch anlegen, bearbeiten, löschen“, „Löschen bestätigen“, „Regelverstöße anzeigen“). Fertig: rot.
- [ ] 5.6 `onAdd()`, `onEdit()` und `onDelete()` umsetzen. Fertig: grün.

## 6. Ansicht Ausleihende

- [ ] 6.1 Test schreiben: Suche und Detailspalte mit Büchern (→ „Person suchen“, „Person auswählen“). Fertig: rot.
- [ ] 6.2 Tabelle, Suche und Detailspalte umsetzen. Fertig: grün.
- [ ] 6.3 Test schreiben: anlegen, bearbeiten, löschen (→ „Person anlegen, bearbeiten, löschen“). Fertig: rot.
- [ ] 6.4 `onAdd()`, `onEdit()` und `onDelete()` umsetzen. Fertig: grün.

## 7. Ansicht Ausleihe und Rückgabe

- [ ] 7.1 Test schreiben: erlaubte Zeichen und falsches Präfix (→ „ID-Felder“). Fertig: rot.
- [ ] 7.2 ID-Felder und `onInputChanged()` umsetzen. Fertig: grün.
- [ ] 7.3 Test schreiben: Name, Titel und Status vor dem Buchen (→ „Kontrollanzeige“). Fertig: rot.
- [ ] 7.4 `showPreview()` umsetzen. Fertig: grün.
- [ ] 7.5 Test schreiben: Ausleihe, Rückgabe und Tagesliste (→ „Ansicht Ausleihe und Rückgabe“, „Vorgänge des aktuellen Tages“). Fertig: rot.
- [ ] 7.6 `onLend()`, `onReturn()` und die Tagesliste umsetzen. Fertig: grün.

## 8. Ansicht Tagesbericht

- [ ] 8.1 Test schreiben: Datum wählen, morgiges Datum, Anzahlen und Vorgänge (→ „Ansicht Tagesbericht“, „Datumsauswahl“). Fertig: rot.
- [ ] 8.2 `onDateChanged(date)` und `showReport(report)` umsetzen. Fertig: grün.

## 9. Abschluss

- [ ] 9.1 Alle Ansichten und Dialoge mit dem Mockup vergleichen (→ „Vergleich mit dem Mockup“). Fertig: Abweichungen behoben oder begründet.
- [ ] 9.2 Eine Person ohne Einweisung ein Buch anlegen und ausleihen lassen (→ „Erste Benutzung“). Fertig: Beobachtungen notiert.
- [ ] 9.3 Pull Request öffnen. Fertig: alle Prüfungen grün.
