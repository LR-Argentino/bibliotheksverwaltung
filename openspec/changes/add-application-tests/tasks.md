# Tasks

**Lernmodus (gilt für /opsx:apply):** Die KI erklärt den Task, schlägt Testfälle vor und prüft meinen Code (Review). Produktivcode schreibt sie nur, wenn ich ausdrücklich darum bitte, und erklärt ihn dann Zeile für Zeile. Wird ein Fehler gefunden, entsteht zuerst ein Test, der ihn nachweist, dann die Behebung.

**Fertig-Kriterium:** „grün“ = der Test und alle vorherigen Tests bestehen. In diesem Schritt sind die Tests selbst das Ergebnis. Schlägt einer fehl, ist er der Nachweis des Fehlers, die Behebung folgt danach.

## 1. Vorbereitung

- [x] 1.1 OE-5.1 bis OE-5.6 entscheiden und in design.md eintragen, betroffene Specs anpassen. Fertig: keine Zeile mehr offen.
- [ ] 1.2 Feature-Branch `add-application-tests` anlegen. Fertig: `git branch --show-current` zeigt ihn.
- [ ] 1.3 Target `integration_tests` mit Label `integration` und temporärem Ordner je Test anlegen (→ „Integrationstests mit echten Dateien“). Fertig: `ctest -L integration` startet es, der Ordner ist danach entfernt.

## 2. Integrationstests

- [ ] 2.1 Test schreiben: I1 Speichern und neu laden. Fertig: grün.
- [ ] 2.2 Test schreiben: I2 Start ohne Dateien. Fertig: grün.
- [ ] 2.3 Test schreiben: I9 Umlaute und Sonderzeichen. Fertig: grün.
- [ ] 2.4 Test schreiben: I3 gekürzte Datei und I4 verändertes Byte. Fertig: grün, Datei unverändert.
- [ ] 2.5 Test schreiben: I5 falsche Kennung und I6 unbekannte Formatversion. Fertig: grün, Meldung zu I6 nennt die Version.
- [ ] 2.6 Test schreiben: I7 Abbruch beim Speichern. Fertig: grün.
- [ ] 2.7 Test schreiben: I8 schreibgeschützte Datei. Fertig: grün, Bestand unverändert.

## 3. End-to-End-Tests

- [ ] 3.1 Hilfen für Klicks, Eingaben und modale Dialoge anlegen (→ „End-to-End-Tests der Verwaltung“). Fertig: ein Probetest liest einen Dialogtext und schließt den Dialog.
- [ ] 3.2 Test schreiben: E1 Buch verwalten. Fertig: grün.
- [ ] 3.3 Test schreiben: E2 ungültige Eingabe. Fertig: grün.
- [ ] 3.4 Test schreiben: E3 Ausleihe und E5 Rückgabe. Fertig: grün.
- [ ] 3.5 Test schreiben: E4 doppelte Ausleihe und E6 Rückgabe ohne Ausleihe. Fertig: grün.
- [ ] 3.6 Test schreiben: E7 unbekannte ID und E13 vertauschte IDs. Fertig: grün.
- [ ] 3.7 Test schreiben: E8 Löschen mit offener Ausleihe. Fertig: grün.
- [ ] 3.8 Test schreiben: E9 Suche. Fertig: grün.
- [ ] 3.9 Test schreiben: E10 Tagesbericht. Fertig: grün.
- [ ] 3.10 Test schreiben: E11 Neustart. Fertig: grün.
- [ ] 3.11 Test schreiben: E12 beschädigte Datei. Fertig: grün.
- [ ] 3.12 Alle End-to-End-Tests in der CI ohne Bildschirm ausführen. Fertig: Pipeline grün.

## 4. Lasttest

- [ ] 4.1 Test schreiben: gleicher Startwert ergibt gleiche Testdaten (→ „Wiederholbare Testdaten“). Fertig: rot.
- [ ] 4.2 Erzeugung der Testdaten umsetzen. Fertig: grün, Mengen stimmen.
- [ ] 4.3 Test schreiben: Laden beim Start und Speichern nach einer Ausleihe im Programm `load_tests` (→ „Lasttest“). Fertig: beide unter 1 s.
- [ ] 4.4 Test schreiben: Textsuche und Tagesbericht (→ „Textsuche“, „Tagesbericht unter Last“). Fertig: beide unter 1 s.
- [ ] 4.5 Prüfen, dass die Pipeline den Lasttest nicht startet (→ „Lasttest“). Fertig: kein Eintrag im Protokoll der CI.
- [ ] 4.6 Messwerte mit Rechner und Build-Art festhalten. Fertig: Werte stehen im Pull Request.

## 5. Abnahme

- [ ] 5.1 Tabelle „Abnahmekriterien“ in proposal.md durchgehen. Fertig: jedes genannte Szenario besteht.
- [ ] 5.2 Pull Request öffnen. Fertig: alle Prüfungen grün, Abdeckung mindestens 80 %.
- [ ] 5.3 ZIP-Archiv mit Programm und Testdaten erstellen (→ „Abgabe der Testdaten“). Fertig: entpackt und Programm mit den Testdaten gestartet.
