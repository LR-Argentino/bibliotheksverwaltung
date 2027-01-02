# desktop-ui Specification

## Purpose

Macht alle Anwendungsfälle der Bibliothek in einem Desktop-Programm ohne Schulung bedienbar, vermeidet Eingabefehler und erklärt aufgetretene Fehler verständlich.

## Requirements

### Requirement: Hauptfenster
`MainWindow` SHALL eine Navigationsleiste und eine Statusleiste haben und `showView(view)` sowie `updateStatusBar(lastSaved)` anbieten. Die Statusleiste MUST zeigen, wann die Daten zuletzt gespeichert wurden.

#### Scenario: Ansicht wechseln
- **WHEN** in der Navigationsleiste „Tagesbericht“ gewählt wird
- **THEN** zeigt das Hauptfenster die Ansicht „Tagesbericht“

#### Scenario: Speicherzeitpunkt
- **WHEN** eine Änderung gespeichert wurde
- **THEN** zeigt die Statusleiste den Zeitpunkt des Speicherns

#### Scenario: Noch nie gespeichert
- **WHEN** das Programm ohne Dateien startet
- **THEN** zeigt die Statusleiste „Noch nicht gespeichert“

### Requirement: Vier Ansichten
Das Hauptfenster SHALL genau vier Ansichten anbieten: „Bücher“, „Ausleihende“, „Ausleihe & Rückgabe“ und „Tagesbericht“.

#### Scenario: Navigationsleiste
- **WHEN** das Programm gestartet ist
- **THEN** enthält die Navigationsleiste genau diese vier Einträge

#### Scenario: Startansicht
- **WHEN** das Programm gestartet ist
- **THEN** ist die Ansicht „Ausleihe & Rückgabe“ geöffnet

### Requirement: Ansicht Bücher
`BookView` SHALL eine Tabelle, ein Suchfeld, einen Statusfilter und eine Detailspalte haben. Sie reagiert mit `onSearchChanged(text)`, `onFilterChanged(status)`, `onAdd()`, `onEdit()` und `onDelete()`.

#### Scenario: Suchen und filtern
- **WHEN** ein Suchbegriff eingegeben oder der Statusfilter geändert wird
- **THEN** zeigt die Tabelle nur die passenden Bücher

#### Scenario: Buch anlegen, bearbeiten, löschen
- **WHEN** ein Buch angelegt, bearbeitet oder gelöscht wurde
- **THEN** zeigt die Tabelle den neuen Stand

### Requirement: Ansicht Ausleihende
`MemberView` SHALL eine Tabelle, ein Suchfeld und eine Detailspalte haben. Sie reagiert mit `onSearchChanged(text)`, `onAdd()`, `onEdit()` und `onDelete()`.

#### Scenario: Person suchen
- **WHEN** ein Suchbegriff eingegeben wird
- **THEN** zeigt die Tabelle nur die passenden Personen

#### Scenario: Person anlegen, bearbeiten, löschen
- **WHEN** eine Person angelegt, bearbeitet oder gelöscht wurde
- **THEN** zeigt die Tabelle den neuen Stand

### Requirement: Ansicht Ausleihe und Rückgabe
`LoanView` SHALL für die Ausleihe Ausweis-Nr. und Buch-ID abfragen, für die Rückgabe nur die Buch-ID. Sie reagiert mit `onInputChanged()`, `showPreview()`, `onLend()` und `onReturn()`.

#### Scenario: Ausleihe buchen
- **WHEN** Ausweis-Nr. und Buch-ID eingegeben sind und die Ausleihe gebucht wird
- **THEN** ist das Buch an diese Person ausgeliehen

#### Scenario: Rückgabe buchen
- **WHEN** nur die Buch-ID eingegeben ist und die Rückgabe gebucht wird
- **THEN** ist das Buch wieder verfügbar

### Requirement: Kontrollanzeige
Vor dem Buchen SHALL die Ansicht „Ausleihe & Rückgabe“ Name, Titel und Status zur Kontrolle zeigen.

#### Scenario: Gültige IDs
- **WHEN** eine vorhandene Ausweis-Nr. und eine vorhandene Buch-ID eingegeben sind
- **THEN** zeigt die Ansicht Name, Titel und Status, bevor gebucht wird

### Requirement: Vorgänge des aktuellen Tages
Die Ansicht „Ausleihe & Rückgabe“ SHALL die Vorgänge des aktuellen Tages in einer Tabelle auflisten.

#### Scenario: Neuer Vorgang
- **WHEN** eine Ausleihe oder Rückgabe gebucht wurde
- **THEN** erscheint der Vorgang in der Tabelle

### Requirement: Ansicht Tagesbericht
`ReportView` SHALL für ein wählbares Datum die Anzahl der Ausleihen, die Anzahl der Rückgaben und alle Vorgänge zeigen. Sie reagiert mit `onDateChanged(date)` und `showReport(report)`.

#### Scenario: Datum wählen
- **WHEN** ein anderes Datum gewählt wird
- **THEN** zeigt die Ansicht die beiden Anzahlen und alle Vorgänge dieses Tages

### Requirement: Detailspalte
Die Detailspalte SHALL den ausgewählten Datensatz und seine aktuellen Ausleihen zeigen: bei einem Buch, an wen und seit wann es ausgeliehen ist (`lendDate`), bei einer Person deren Bücher (`loansOfMember`).

#### Scenario: Ausgeliehenes Buch auswählen
- **WHEN** ein ausgeliehenes Buch ausgewählt wird
- **THEN** zeigt die Detailspalte seine Daten, die ausleihende Person und das Ausleihdatum

#### Scenario: Person auswählen
- **WHEN** eine Person mit ausgeliehenen Büchern ausgewählt wird
- **THEN** zeigt die Detailspalte ihre Daten und diese Bücher

### Requirement: Dialoge zum Anlegen und Bearbeiten
`BookDialog` und `MemberDialog` SHALL dem Anlegen und Bearbeiten mit Feldprüfung dienen und `validateFields()`, `markInvalid(field, message)` und `input()` anbieten.

#### Scenario: Datensatz bearbeiten
- **WHEN** ein vorhandener Datensatz zum Bearbeiten geöffnet wird
- **THEN** zeigt der Dialog seine aktuellen Werte und prüft jede Änderung

### Requirement: IDs nur anzeigen
Buch-ID und Ausweis-Nr. SHALL in den Dialogen angezeigt werden, aber nicht eingebbar sein, weil das Programm sie vergibt. Beim Anlegen steht dort „Wird automatisch vergeben.“

#### Scenario: ID im Dialog
- **WHEN** ein Dialog zum Bearbeiten geöffnet ist
- **THEN** ist die ID sichtbar und lässt sich nicht ändern

#### Scenario: Neuer Datensatz
- **WHEN** ein Dialog zum Anlegen geöffnet ist
- **THEN** steht anstelle der ID „Wird automatisch vergeben.“

### Requirement: Tabellenmodelle
`BookTableModel`, `MemberTableModel` und `TransactionTableModel` SHALL `setItems(list)` und `itemAt(row)` anbieten. Das Sortieren übernimmt die Sortierfunktion der Qt-Tabelle.

#### Scenario: Nach Spalte sortieren
- **WHEN** eine Tabelle nach einer Spalte sortiert und dann eine Zeile ausgewählt wird
- **THEN** ist die Tabelle sortiert und die Auswahl liefert den angezeigten Datensatz

### Requirement: Erscheinungsjahr als Zahlenfeld
Das Erscheinungsjahr SHALL ein Zahlenfeld mit den Grenzen 1450 bis aktuelles Jahr sein.

#### Scenario: Grenzen des Zahlenfelds
- **WHEN** ein Jahr eingestellt wird
- **THEN** sind nur Werte von 1450 bis zum aktuellen Jahr möglich

### Requirement: Datumsauswahl
Das Datum SHALL über eine Datumsauswahl gewählt werden und höchstens heute sein.

#### Scenario: Morgiges Datum
- **WHEN** das Datum von morgen gewählt werden soll
- **THEN** ist das nicht möglich

### Requirement: ISBN-Feld
Das ISBN-Feld SHALL nur Ziffern, Bindestriche und „X“ annehmen, höchstens 17 Zeichen.

#### Scenario: Unzulässiges Zeichen
- **WHEN** im ISBN-Feld „a“ oder ein 18. Zeichen getippt wird
- **THEN** wird das Zeichen nicht angenommen

### Requirement: ID-Felder
ID-Felder SHALL nur Ziffern mit optionalem Präfix „B-“ bzw. „A-“ annehmen. Ein falsches Präfix MUST sofort gemeldet werden, damit eine Vertauschung von Ausweis-Nr. und Buch-ID auffällt.

#### Scenario: Vertauschte ID
- **WHEN** in das Feld Buch-ID eine Ausweis-Nr. eingegeben wird
- **THEN** wird das falsche Präfix sofort am Feld gemeldet

### Requirement: Höchstlängen der Felder
Alle Textfelder SHALL die Höchstlängen aus `input-validation` haben. Das Suchfeld nimmt höchstens 100 Zeichen an.

#### Scenario: Höchstlänge erreicht
- **WHEN** im Suchfeld bereits 100 Zeichen stehen und weitergetippt wird
- **THEN** wird kein weiteres Zeichen angenommen

### Requirement: Speichern sperren
„Speichern“ SHALL gesperrt bleiben, bis alle Pflichtfelder gültig sind.

#### Scenario: Pflichtfeld ungültig
- **WHEN** mindestens ein Pflichtfeld ungültig ist
- **THEN** ist „Speichern“ gesperrt

#### Scenario: Alle Pflichtfelder gültig
- **WHEN** alle Pflichtfelder gültig sind
- **THEN** ist „Speichern“ freigegeben

### Requirement: Löschen bestätigen
Ein Datensatz MUST erst nach einer Bestätigung gelöscht werden.

#### Scenario: Löschen abbrechen
- **WHEN** die Bestätigung abgelehnt wird
- **THEN** bleibt der Datensatz erhalten

#### Scenario: Löschen bestätigt
- **WHEN** die Bestätigung angenommen wird und keine Regel dagegen spricht
- **THEN** wird der Datensatz gelöscht

#### Scenario: Text der Bestätigung bei Büchern
- **WHEN** das Buch „Das Schloss“ (B-01043) gelöscht werden soll
- **THEN** fragt der Dialog „Buch wirklich löschen?“ mit dem Text „‚Das Schloss‘ (B-01043) wird dauerhaft aus daten/buecher.dat entfernt. Das lässt sich nicht rückgängig machen.“

#### Scenario: Text der Bestätigung bei Personen
- **WHEN** die Person Lena Hoffmann (A-0042) gelöscht werden soll
- **THEN** fragt der Dialog „Person wirklich löschen?“ mit dem Text „Lena Hoffmann (A-0042) wird dauerhaft aus daten/ausleihende.dat entfernt. Das lässt sich nicht rückgängig machen.“

### Requirement: Feldfehler anzeigen
Feldfehler SHALL am Feld markiert und erklärt werden.

#### Scenario: Mehrere Feldfehler
- **WHEN** mehrere Felder fehlerhaft sind
- **THEN** ist jedes dieser Felder markiert und zeigt seine Meldung

### Requirement: Regelverstöße anzeigen
Verstöße gegen Geschäftsregeln SHALL als modaler Dialog mit den Texten aus `input-validation` erscheinen.

#### Scenario: Verstoß gegen eine Geschäftsregel
- **WHEN** `LibraryService` einen Verstoß gegen eine Geschäftsregel meldet
- **THEN** erscheint ein modaler Dialog mit genau dem gelieferten Meldungstext

### Requirement: Beschädigte Datei beim Start
Ist beim Start eine Datei beschädigt, SHALL ein Dialog mit dem Dateinamen erscheinen, der nur „Beenden“ anbietet. Danach MUST sich das Programm beenden. Die Datei bleibt unverändert.

#### Scenario: Start mit beschädigter Datei
- **WHEN** das Programm mit einer beschädigten Datei startet und „Beenden“ gewählt wird
- **THEN** hat der Dialog den Dateinamen genannt, das Programm ist beendet und die Datei unverändert

### Requirement: Bedienbarkeit und Gestaltung
Das Programm SHALL ohne Schulung bedienbar sein. Alle Ansichten MUST einheitlich gestaltet sein, das Layout folgt dem Mockup. Elemente, die nur im Mockup stehen, entfallen.

#### Scenario: Vergleich mit dem Mockup
- **WHEN** die vier Ansichten und die Dialoge mit dem Mockup verglichen werden
- **THEN** stimmt die Anordnung überein und gleiche Elemente sehen in allen Ansichten gleich aus

#### Scenario: Erste Benutzung
- **WHEN** eine Person das Programm zum ersten Mal benutzt
- **THEN** kann sie ohne Schulung ein Buch anlegen und ausleihen

### Requirement: Farben
Die Oberfläche SHALL die Farben aus dem Mockup verwenden und immer hell sein, auch wenn das Betriebssystem im dunklen Modus läuft. Alle Ansichten und Dialoge MUST dieselben Werte benutzen:

| Verwendung | Fläche | Text | Rahmen |
|---|---|---|---|
| Fenster | `#E9ECF1` | `#1D2330` | – |
| Karte, Tabelle, Dialog, Eingabefeld | `#FFFFFF` | `#1D2330` | `#D5D9E0`, Eingabefeld `#C5CCD6` |
| Nebentext, Beschriftung, Spalte mit ID | – | `#4A5466`, kleine Beschriftung `#5A6474` | – |
| Beschriftung von Statusfilter und Datum, Feldbeschriftungen in den Dialogen | – | `#1D2330` | – |
| Navigationsleiste | `#F7F8FA` | `#2B3341` | `#D5D9E0` |
| Navigationseintrag, Maus darüber | `#E4E9F0` | `#2B3341` | – |
| Navigationseintrag, gewählt | `#DCE8F5` | `#164F80` | – |
| Statusleiste | `#DDE2EA` | `#3A4352` | `#C9D0DA` |
| Tabellenkopf | `#F3F5F8` | `#4A5466` | `#D5D9E0` |
| Tabellenzeile | `#FFFFFF` | `#1D2330` | Trennlinie `#EBEEF2` |
| Tabellenzeile, gewählt | `#E6F0FA` | `#1D2330` | – |
| Knopf | `#FFFFFF`, Maus darüber `#F1F4F8` | `#1D2330` | `#C5CCD6` |
| Hauptknopf („Neues Buch“, „Speichern“, „… buchen“, „OK“) | `#1F6FB2`, Maus darüber `#16548A` | `#FFFFFF` | wie Fläche |
| Hauptknopf, gesperrt | `#C9D0DA` | `#4A5466` | wie Fläche |
| Löschen in einer Ansicht | `#FFFFFF` | `#B42318` | `#E3B1AB` |
| Löschen in der Bestätigung | `#B42318`, Maus darüber `#912018` | `#FFFFFF` | wie Fläche |
| Feld mit Fokus | `#FFFFFF` | `#1D2330` | `#1F6FB2` |
| Feld nur zum Lesen | `#F3F5F8` | `#4A5466` | `#C5CCD6` |
| Feld mit Fehler, Meldung darunter | `#FFF8F7` | `#1D2330`, Meldung `#A4201A` | `#B42318` |
| Schild „Verfügbar“ | `#E3F3E8` | `#1E6B3D` | – |
| Schild „Ausgeliehen“ und „Ausleihe“ | `#FDF1D8` | `#7A4F00` | – |
| Schild „Rückgabe“ | `#E6F0FA` | `#164F80` | – |
| Hinweis „Ausgeliehen an …“ | `#FDF1D8` | `#5C3B00` | – |
| Kontrollanzeige | `#F6F8FB` | `#1D2330` | `#E1E5EB` |

#### Scenario: Dunkler Modus des Betriebssystems
- **WHEN** das Betriebssystem im dunklen Modus läuft und das Programm startet
- **THEN** erscheint die Oberfläche trotzdem in den hellen Farben

#### Scenario: Hauptknopf
- **WHEN** die Ansicht „Bücher“ geöffnet ist
- **THEN** hat „Neues Buch“ die Fläche `#1F6FB2` und „Löschen“ bei gewähltem Buch die Schrift `#B42318`

#### Scenario: Status als Schild
- **WHEN** die Tabelle ein verfügbares und ein ausgeliehenes Buch zeigt
- **THEN** steht der Status jeweils in einem Schild mit den Farben für „Verfügbar“ bzw. „Ausgeliehen“

#### Scenario: Vorgang als Schild
- **WHEN** eine Tabelle eine Ausleihe und eine Rückgabe zeigt
- **THEN** steht der Vorgang jeweils in einem Schild mit den Farben für „Ausleihe“ bzw. „Rückgabe“

### Requirement: Symbole und Fenstertitel
Die vier Einträge der Navigationsleiste, der Knopf zum Anlegen und das Suchfeld SHALL die Symbole aus dem Mockup zeigen. Der Fenstertitel MUST die geöffnete Ansicht nennen.

#### Scenario: Titel der Ansicht
- **WHEN** die Ansicht „Bücher“ geöffnet wird
- **THEN** lautet der Fenstertitel „Bibliotheksverwaltung – Bücher“
