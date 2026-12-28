# Tasks

**Lernmodus (gilt für /opsx:apply):** Die KI erklärt den Task, schlägt Testfälle vor und prüft meinen Code (Review). Produktivcode schreibt sie nur, wenn ich ausdrücklich darum bitte, und erklärt ihn dann Zeile für Zeile. Wird ein Fehler gefunden, entsteht zuerst ein Test, der ihn nachweist, dann die Behebung.

**Fertig-Kriterium:** „rot“ = der Test läuft und schlägt aus dem erwarteten Grund fehl. „grün“ = der Test und alle vorherigen Tests bestehen.

Bei der Pipeline übernimmt ein bewusst ausgelöster Fehler in einem Wegwerf-Branch die Rolle des Tests.

## 1. Vorbereitung

- [x] 1.1 OE-1.1 bis OE-1.5 entscheiden und in design.md eintragen. Fertig: keine Zeile mehr offen.
- [x] 1.2 Feature-Branch `setup-build-and-ci` anlegen. Fertig: `git branch --show-current` zeigt ihn.

## 2. Targets und Testprogramme

- [x] 2.1 Vorhandene Targets prüfen (→ „Bibliothek bib_core“, „App-Target“). Fertig: `bib_core` enthält kein Qt, die App entsteht als Bundle.
- [x] 2.2 Test schreiben: Platzhaltertest mit Qt Test gemäß OE-1.5 (→ „Testprogramme“). Fertig: rot, weil das Target `e2e_tests` fehlt.
- [x] 2.3 Target `e2e_tests` mit Qt Test anlegen und bei CTest registrieren (→ „Tests beider Frameworks ausführen“). Fertig: grün.
- [x] 2.4 CTest-Labels `unit` und `e2e` vergeben, `integration` vorsehen (→ „Teststufen in der Pipeline“). Fertig: `ctest -L unit` und `ctest -L e2e` starten jeweils nur ihre Tests.
- [x] 2.5 `e2e_tests` ohne Bildschirm starten (→ „End-to-End-Tests ohne Bildschirm“). Fertig: grün mit der Plattform `offscreen`.

## 3. Sanitizer

- [x] 3.1 Test schreiben: vorübergehend je ein Test mit ungültigem Speicherzugriff und mit undefiniertem Verhalten (→ „Speicherfehler“, „Undefiniertes Verhalten“). Fertig: beide Fehler bleiben ohne Sanitizer unbemerkt.
- [x] 3.2 CMake-Option für AddressSanitizer und UndefinedBehaviorSanitizer ergänzen (→ „Debug-Build mit Sanitizern“). Fertig: beide Fehler werden gemeldet, der Testlauf bricht ab.
- [x] 3.3 Fehlertests wieder entfernen. Fertig: alle Tests grün mit aktivierten Sanitizern.

## 4. Pipeline

- [x] 4.1 Workflow mit den Auslösern Push und Pull Request und dem Debug-Build mit Sanitizern auf macOS und Windows anlegen (→ „Auslöser der Pipeline“, „Prüfung auf macOS und Windows“). Fertig: ein Push startet einen grünen Lauf auf beiden Systemen.
- [x] 4.2 Schritte für Unit-, Integrations- und End-to-End-Tests ergänzen (→ „Alle Teststufen laufen“, „Vollständige Regressionstests“). Fertig: alle drei Schritte erscheinen auf beiden Systemen im Protokoll.
- [x] 4.3 Roten Fall auslösen: einen fehlschlagenden Test in einen Wegwerf-Branch pushen. Fertig: Lauf ist rot.
- [x] 4.4 Prüfen, dass kein Schritt einen Lasttest startet (→ „Pipeline ohne Lasttest“). Fertig: Regel steht als Kommentar im Workflow.

## 5. Testabdeckung

- [x] 5.1 Abdeckung lokal messen (→ „Testabdeckung der Programmlogik“). Fertig: Bericht nennt einen Prozentwert für die Programmlogik.
- [x] 5.2 Roten Fall auslösen: ungetestete Funktion in einem Wegwerf-Branch (→ „Abdeckung zu niedrig“). Fertig: Messung liegt unter 80 %.
- [x] 5.3 Grenze von 80 % in die Pipeline einbauen. Fertig: auf beiden Systemen Wegwerf-Branch rot, Feature-Branch grün.

## 6. Branch-Schutz

- [x] 6.1 Pull Request öffnen. Fertig: alle Prüfungen erscheinen im Pull Request (→ „Pull Request“).
- [x] 6.2 Branch-Schutz für `master` einrichten, alle Prüfungen als Pflicht (→ „Merge-Sperre für master“). Fertig: GitHub zeigt die Regel an.
- [x] 6.3 Pull Request aus einem Branch mit rotem Test öffnen (→ „Eine Prüfung rot“). Fertig: Merge ist gesperrt. Danach schließen.
- [x] 6.4 Eigenen Pull Request prüfen (→ „Alles grün“). Fertig: Merge ist erlaubt.
