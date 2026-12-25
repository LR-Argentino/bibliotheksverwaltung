# Design

## Context

Motivation: siehe proposal.md, „Why“. Pipeline, Testlabels und das Programm `e2e_tests` stammen aus Schritt 1, die Fensterklassen aus Schritt 4.

## Goals / Non-Goals

**Goals:** Jeder Testfall des Konzepts ist unter seiner Kennung (I1, E1 …) im Testcode auffindbar.

**Non-Goals:** Bildvergleich der Oberfläche, Lastmessung auf CI-Servern.

## Decisions

**Eigener temporärer Ordner je Test.** Die Tests beeinflussen sich nicht und berühren nie echte Daten. Alternative: gemeinsamer Ordner mit Aufräumen. Verworfen, weil ein Abbruch Reste hinterlässt.

**Beschädigte Dateien entstehen im Test** aus einer gültigen Datei, bei der gezielt Bytes geändert werden. Alternative: fertige Binärdateien im Repo. Verworfen, weil man ihnen den Fehler nicht ansieht. Für I6 muss die Prüfsumme nach dem Ändern der Version neu berechnet werden, sonst wäre unklar, welche Prüfung anschlägt.

**Modale Dialoge** werden im Test über einen Timer gelesen und geschlossen.

**Neustart (E11)** wird durch Beenden und Neuaufbau von `LibraryService` und `MainWindow` auf demselben Ordner nachgestellt.

**Lasttest als eigenes Programm** `load_tests`, ohne CTest-Label der Pipeline.

**Erwartete Zeiten** aus den Komplexitäten von Schritt 3: Laden O(n), Textsuche O(n·m), Tagesbericht O(log n + k), Speichern O(n), weil jede betroffene Datei ganz geschrieben wird. Bei höchstens 50 000 Datensätzen je Datei liegt das deutlich unter 1 s.

## Risks / Trade-offs

- [Tests rund um Mitternacht liefern falsche Tageslisten] → Uhr von außen vorgeben (OE-3.11).
- [Zeiten hängen vom Rechner ab] → Rechner und Build-Art im Ergebnis notieren.

## Offene Entscheidungen

Stand 25.12.2026: Alle Empfehlungen sind bestätigt.

| Nr. | Frage | Entscheidung |
|---|---|---|
| OE-5.1 | E7 nennt den Dialog „kein Buch mit der ID …“, der feste Text lautet „Zur Buch-ID ‚B-09999‘ existiert kein Buch. …“. Welcher gilt? | Der feste Text aus der Meldungstabelle |
| OE-5.2 | Wie wird I7 ausgelöst (Abbruch nach dem Schreiben der temporären Datei)? | Zustand nachstellen: gültige alte Datei und übrig gebliebene temporäre Datei, dann laden |
| OE-5.3 | Muss für E12 der echte Programmstart geprüft werden oder genügt der Startablauf im Testprogramm? | Startablauf im Testprogramm |
| OE-5.4 | Lasttest als Debug- oder Release-Build? | Release, ohne Sanitizer |
| OE-5.5 | Welcher Startwert, und liegen die erzeugten Dateien im Repo oder nur im ZIP-Archiv? | Fester Wert im Code (Zahl frei wählbar), Dateien nur im ZIP-Archiv |
| OE-5.6 | Wer erstellt das ZIP-Archiv, von Hand oder per Skript? | Von Hand |
