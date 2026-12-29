# Proposal

## Why

Die Ordnerstruktur weicht vom [Pitchfork Layout (PFL)](https://joholl.github.io/pitchfork-website/#intro) ab, das für dieses Projekt verbindlich ist. Der Umbau lohnt sich jetzt: `bib_core` hat erst drei Quelldateien, und mit jedem weiteren Task wird er aufwendiger.

**Projektplan:** kein eigener Schritt, sondern ein Einschub in Schritt 2: nach Abschnitt 2 von `add-domain-validation-storage`, vor dessen Task 3.1. Eigener Feature-Branch, Merge nur per Pull Request.

## What Changes

- `core/` und `app/` werden zu Submodulen unter `libs/`: `libs/core/` und `libs/app/`.
- Quellen liegen wie die Header in Unterordnern nach Namespace, z. B. `libs/core/src/bib/Book.cpp` passend zu `libs/core/include/bib/Book.hpp`.
- `scripts/` wird zu `tools/`.
- `build/` ist der einzige Ordner für Build-Ergebnisse, mit einem Unterordner je Konfiguration, und wird von Git ignoriert.
- Die Tests lassen sich beim Konfigurieren abschalten (PFL 2.4). Standard bleibt: eingeschaltet.
- Pfade in CMake, CI, `CLAUDE.md`, `openspec/config.yaml` und den offenen Änderungen werden angepasst.

**Ausdrücklich nicht enthalten:**
- Änderungen am Verhalten des Programms, an Klassen, Targets oder Include-Pfaden (`"bib/Book.hpp"` bleibt)
- Umbenennen oder Umsortieren der Tests, `tests/` entspricht PFL bereits (3.2.2)
- README (von PFL empfohlen) und LICENSE (nur bei Weitergabe nötig)
- Änderungen an archivierten OpenSpec-Änderungen

## Capabilities

### New Capabilities

Keine.

### Modified Capabilities

- `project-setup`: neue Anforderungen an die Ordnerstruktur und an abschaltbare Tests. Die Abdeckung wird über `libs/core/` statt `core/` gemessen.

## Impact

- Verschoben: alle Dateien aus `core/`, `app/` und `scripts/`
- Angepasst: `CMakeLists.txt`, `core/CMakeLists.txt`, `app/CMakeLists.txt`, `.gitignore`, `.github/workflows/ci.yml`, `coverage.sh`, `CLAUDE.md`, `openspec/config.yaml`
- Pfadangaben in `add-domain-validation-storage`, `add-library-services` und `add-desktop-ui`
- Lokal in CLion: Build-Ordner der CMake-Profile neu einstellen
