# Proposal

## Why

Das CMake-Gerüst steht, aber nichts prüft Änderungen automatisch: Es gibt keine CI, keine Sanitizer, keine Abdeckungsmessung und keinen Branch-Schutz. Diese Absicherung muss vor dem ersten Produktivcode stehen, damit alle weiteren Schritte testgetrieben und geschützt entstehen.

**Projektplan:** Schritt 1 von 5 (Build und CI). Eigener Feature-Branch, Merge nur per Pull Request.

## What Changes

- Die vorhandenen Targets `bib_core` und `bibliotheksverwaltung` (App) werden als Vertrag festgehalten.
- Zum GoogleTest-Programm `core_tests` kommt ein Testprogramm mit Qt Test.
- Neue GitHub-Actions-Pipeline bei jedem Push und jedem Pull Request, auf macOS und Windows mit denselben Prüfungen: Debug-Build mit AddressSanitizer und UndefinedBehaviorSanitizer, Unit-, Integrations- und End-to-End-Tests, Messung der Testabdeckung (mindestens 80 %).
- Branch-Schutz für `master`: Merge nur, wenn alles grün ist.

**Ausdrücklich nicht enthalten:**
- Programmlogik, Persistenz und Oberfläche (Schritte 2 bis 4)
- Integrations- und End-to-End-Testfälle I1–I9 und E1–E13 sowie der Lasttest (Schritt 5). Die Pipeline stellt nur ihre Ausführung bereit.
- Entfernen des Version-Platzhalters (Schritt 2, sobald echter Code existiert)

## Capabilities

### New Capabilities
- `project-setup`: Build-Targets, CI-Pipeline, Abdeckungsgrenze und Merge-Sperre.

### Modified Capabilities

Keine.

## Impact

- `CMakeLists.txt`, `tests/CMakeLists.txt`, neuer Workflow unter `.github/workflows/`
- Einstellungen des GitHub-Repositorys (Branch-Schutz für `master`)
- `core/` und `app/` bleiben inhaltlich unverändert
