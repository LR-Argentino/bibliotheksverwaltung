# Spec Delta

## Purpose

Weist nach, dass Anwendungslogik, Binärdateien und Oberfläche zusammen funktionieren und auch bei großen Datenmengen schnell antworten.

## ADDED Requirements

### Requirement: Integrationstests mit echten Dateien
Die Integrationstests SHALL mit GoogleTest `LibraryService` zusammen mit `BinaryStorage` prüfen, mit echten Dateien in einem temporären Ordner.

#### Scenario: I1 Speichern und neu laden
- **WHEN** Bücher, Personen und Vorgänge gespeichert werden und eine neue Instanz sie lädt
- **THEN** sind alle Datensätze und die nächsten freien IDs identisch

#### Scenario: I2 Start ohne Dateien
- **WHEN** ohne Dateien gestartet wird
- **THEN** ist der Bestand leer und es gibt keinen Fehler

#### Scenario: I9 Umlaute und Sonderzeichen
- **WHEN** Texte mit Umlauten und Sonderzeichen gespeichert und geladen werden
- **THEN** sind die Texte identisch

### Requirement: Integrationstests mit beschädigten Dateien
Die Integrationstests SHALL nachweisen, dass beschädigte und unbekannte Dateien als `CorruptFile` erkannt werden.

#### Scenario: I3 Gekürzte Datei
- **WHEN** eine Datei um einige Bytes gekürzt ist
- **THEN** ist das Ergebnis `CorruptFile` und die Datei unverändert

#### Scenario: I4 Verändertes Byte
- **WHEN** ein Byte in einem Datensatz verändert ist
- **THEN** ist das Ergebnis `CorruptFile` durch die falsche Prüfsumme

#### Scenario: I5 Falsche Kennung
- **WHEN** eine Datei die falsche Kennung hat, z. B. `ausleihende.dat` als `buecher.dat` geladen wird
- **THEN** ist das Ergebnis `CorruptFile`

#### Scenario: I6 Unbekannte Formatversion
- **WHEN** eine Datei eine unbekannte Formatversion hat
- **THEN** ist das Ergebnis `CorruptFile` mit Hinweis auf die Version

### Requirement: Integrationstests mit Schreibfehlern
Die Integrationstests SHALL nachweisen, dass abgebrochenes oder verweigertes Speichern keine Daten beschädigt.

#### Scenario: I7 Abbruch beim Speichern
- **WHEN** das Speichern nach dem Schreiben der temporären Datei abgebrochen wird
- **THEN** ist die alte Datei vollständig und lesbar

#### Scenario: I8 Schreibgeschützte Datei
- **WHEN** die Datei schreibgeschützt ist und eine Ausleihe gebucht wird
- **THEN** ist das Ergebnis `StorageError` und der Bestand im Speicher unverändert

### Requirement: End-to-End-Tests der Verwaltung
Die End-to-End-Tests SHALL mit Qt Test über simulierte Klicks und Eingaben die Verwaltung der Datensätze prüfen, in der CI ohne Bildschirm.

#### Scenario: E1 Buch verwalten
- **WHEN** ein Buch angelegt, sein Titel geändert und es gelöscht wird
- **THEN** zeigt die Tabelle jeweils den aktuellen Stand

#### Scenario: E2 Ungültige Eingabe
- **WHEN** eine Person mit der E-Mail „name@“ angelegt werden soll
- **THEN** ist das Feld markiert, die Meldung sichtbar und „Speichern“ gesperrt

#### Scenario: E8 Löschen mit offener Ausleihe
- **WHEN** eine Person mit ausgeliehenem Buch gelöscht werden soll
- **THEN** nennt ein Dialog die Anzahl der Bücher und die Person bleibt

### Requirement: End-to-End-Tests von Ausleihe und Rückgabe
Die End-to-End-Tests SHALL mit Qt Test Ausleihe und Rückgabe samt ihren Fehlerfällen prüfen.

#### Scenario: E3 Ausleihe
- **WHEN** Ausweis-Nr. und Buch-ID eingegeben werden und gebucht wird
- **THEN** zeigt die Kontrollanzeige Name und Titel, das Buch ist „ausgeliehen“ und der Vorgang steht in der Tagesliste

#### Scenario: E4 Doppelte Ausleihe
- **WHEN** dasselbe Buch erneut ausgeliehen wird
- **THEN** erscheint der Dialog „bereits ausgeliehen“ und nichts ändert sich

#### Scenario: E5 Rückgabe
- **WHEN** die Buch-ID eingegeben und die Rückgabe gebucht wird
- **THEN** ist das Buch „verfügbar“ und der Vorgang steht in der Tagesliste

#### Scenario: E6 Rückgabe ohne Ausleihe
- **WHEN** die Rückgabe eines verfügbaren Buchs gebucht wird
- **THEN** erscheint der Dialog „nicht ausgeliehen“

#### Scenario: E7 Unbekannte ID
- **WHEN** eine Ausleihe mit nicht vergebener Buch-ID gebucht wird
- **THEN** ist die Kontrollanzeige leer und es erscheint der Dialog „Zur Buch-ID ‚B-09999‘ existiert kein Buch. Bitte die Eingabe prüfen.“ mit der eingegebenen ID

#### Scenario: E13 Vertauschte IDs
- **WHEN** „A-0042“ in das Feld Buch-ID eingegeben wird
- **THEN** ist das Feld markiert, die Meldung „ist eine Ausweis-Nr.“ sichtbar und das Buchen gesperrt

### Requirement: End-to-End-Tests von Suche und Bericht
Die End-to-End-Tests SHALL mit Qt Test die Suche und den Tagesbericht prüfen.

#### Scenario: E9 Suche
- **WHEN** nach „tolk“ und „ÄPFEL“ gesucht und der Filter „ausgeliehen“ gesetzt wird
- **THEN** erscheinen passende Treffer und der Filter wirkt

#### Scenario: E10 Tagesbericht
- **WHEN** 3 Ausleihen und 2 Rückgaben gebucht werden und der Bericht geöffnet wird
- **THEN** zeigt er die Anzahlen 3 und 2 und fünf Vorgänge

### Requirement: End-to-End-Tests der Speicherung
Die End-to-End-Tests SHALL mit Qt Test Neustart und beschädigte Dateien prüfen.

#### Scenario: E11 Neustart
- **WHEN** Daten geändert werden und das Programm geschlossen und neu gestartet wird
- **THEN** sind alle Änderungen vorhanden und die Statusleiste zeigt den Speicherzeitpunkt

#### Scenario: E12 Beschädigte Datei
- **WHEN** eine Datei vor dem Start verändert wurde
- **THEN** erscheint eine Meldung mit dem Dateinamen, das Programm beendet sich und die Datei ist unverändert

### Requirement: Lasttest
Der Lasttest SHALL lokal als Release-Build ohne Sanitizer laufen, nicht in der CI. Seine Testdaten MUST mit festem Startwert erzeugt werden: 10 000 Bücher, 5 000 Personen und 50 000 Vorgänge. Die Zeiten misst die Protokollierung.

#### Scenario: Laden beim Start
- **WHEN** das Programm mit 10 000 Büchern, 5 000 Personen und 50 000 Vorgängen startet
- **THEN** dauert das Laden unter 1 s

#### Scenario: Textsuche
- **WHEN** eine Textsuche über 10 000 Bücher läuft
- **THEN** dauert sie unter 1 s (erwartet: wenige ms)

#### Scenario: Tagesbericht unter Last
- **WHEN** ein Tagesbericht über 50 000 Vorgänge erstellt wird
- **THEN** dauert er unter 1 s

#### Scenario: Speichern nach einer Ausleihe
- **WHEN** bei gleicher Datenmenge eine Ausleihe gebucht wird
- **THEN** dauert das Speichern unter 1 s

#### Scenario: Wiederholbare Testdaten
- **WHEN** die Testdaten zweimal mit demselben Startwert erzeugt werden
- **THEN** sind sie identisch

### Requirement: Abgabe der Testdaten
Die Testdaten des Lasttests SHALL mit dem Programm im ZIP-Archiv abgegeben werden.

#### Scenario: Inhalt des ZIP-Archivs
- **WHEN** das ZIP-Archiv geöffnet wird
- **THEN** enthält es das Programm und die Testdaten
