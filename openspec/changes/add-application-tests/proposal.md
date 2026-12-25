# Proposal

## Why

Die Unit-Tests prüfen die Bausteine einzeln. Ob sie mit echten Dateien und über die Oberfläche zusammenarbeiten und auch bei großen Datenmengen schnell bleiben, ist noch nicht nachgewiesen. Dieser Schritt liefert zugleich die Abnahme gegen die Aufgabenstellung.

**Projektplan:** Schritt 5 von 5 (Integration, End-to-End, Last). Eigener Feature-Branch, Merge nur per Pull Request.

## What Changes

- Integrationstests I1–I9 mit GoogleTest und echten Dateien in einem temporären Ordner
- End-to-End-Tests E1–E13 mit Qt Test, in der CI ohne Bildschirm
- Lasttest mit erzeugten Testdaten, nur lokal

**Ausdrücklich nicht enthalten:**
- Neue Funktionen. Findet ein Test einen Fehler, wird er behoben.
- Lasttest in der CI
- Phase 3 ohne Code: manueller Systemtest mit Testprotokoll, Kurzanleitung, Reflexion

## Abnahmekriterien

Der Schritt ist abgenommen, wenn alle Szenarien dieser Tabelle bestehen:

| Anforderung der Aufgabenstellung | Szenarien |
|---|---|
| Verwaltung von Ausleihenden und Büchern | E1, E8 |
| Eingabe, Bearbeitung und Löschung von Datensätzen | E1, E2, E8 |
| Ausleihen und Rückgabe von Büchern | E3–E7 |
| Suchfunktion für Bücher und Ausleihende | E9, Lasttest |
| Berichtsmodul für tägliche Aktivitäten | E10 |
| Validierung fehlerhafter Eingaben | E2, E4, E6, E7, E8, E13 |
| Speicherung in Binärdateien | E11, E12, I1–I9 |

## Capabilities

### New Capabilities
- `application-testing`: Nachweis des Zusammenspiels über Integrations-, End-to-End- und Lasttests.

### Modified Capabilities

Keine.

## Impact

- Neue Testdateien und Testprogramme in `tests/`
- Testdaten für den Lasttest, die mit dem Programm im ZIP-Archiv abgegeben werden
- Setzt `add-desktop-ui` voraus
