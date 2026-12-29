# Tasks

**Lernmodus (gilt für /opsx:apply):** Die KI erklärt den Task und prüft meine Änderungen (Review). Sie nimmt sie nur selbst vor, wenn ich ausdrücklich darum bitte, und erklärt sie dann Zeile für Zeile.

**Tests:** Das Verhalten bleibt gleich, deshalb entstehen keine neuen Unit-Tests. Die vorhandenen Tests sichern jeden Task ab. „grün“ = Build nach `build/debug` erfolgreich, alle Tests bestehen.

## 1. Vorbereitung

- [x] 1.1 OE-L.2 bis OE-L.4 in design.md bestätigen oder ändern. Fertig: keine Empfehlung mehr offen.
- [x] 1.2 Prüfen, dass kein Branch mit nicht gemergter Arbeit offen ist, dann von `master` den Branch `adopt-pitchfork-layout` anlegen. Fertig: `git branch --no-merged master` ist vor dem Anlegen leer, `git branch --show-current` zeigt den neuen Branch.
- [x] 1.3 `/build/` in `.gitignore` eintragen und mit Sanitizern und Abdeckung nach `build/debug` bauen (→ „Ein Ordner für Build-Ergebnisse“). Konzepte: Out-of-Source-Build, Muster in `.gitignore`. Fertig: grün, `git status` zeigt keine Build-Dateien.

## 2. Verschieben

- [x] 2.1 `scripts/` nach `tools/` verschieben, Aufruf in `ci.yml` und Kommentar im Skript anpassen (→ „Ordnerstruktur nach Pitchfork Layout“). Konzepte: `git mv`, Erkennung von Umbenennungen. Fertig: `bash tools/coverage.sh build/debug 80` läuft durch.
- [x] 2.2 `core/` nach `libs/core/` verschieben, `add_subdirectory` und den Pfad zur Bibliothek samt Texten in `coverage.sh` und `ci.yml` anpassen (→ „Ordnerstruktur nach Pitchfork Layout“, „Testabdeckung der Programmlogik“). Konzepte: Zuordnung von Quell- und Build-Ordner bei `add_subdirectory`. Fertig: grün, `bash tools/coverage.sh build/debug 80` misst dieselben Dateien wie vorher.
- [x] 2.3 Quellen nach `libs/core/src/bib/` verschieben, Quellenliste anpassen und `src/` als privaten Include-Ordner ergänzen (→ „Quellpfade nach Namespace“). Konzepte: `PUBLIC` und `PRIVATE` bei `target_include_directories`. Fertig: grün, keine Quelldatei direkt in `libs/core/src/`.
- [x] 2.4 `app/` nach `libs/app/` und `main.cpp` nach `libs/app/src/bib/app/` verschieben, `add_subdirectory` und Quellenliste anpassen (→ „Quellpfade nach Namespace“). Fertig: grün, die App startet und zeigt das leere Fenster.

## 3. Tests abschaltbar

- [x] 3.1 Option `BIB_BUILD_TESTS` mit Standardwert `PROJECT_IS_TOP_LEVEL` anlegen und `tests/` nur damit einbinden (→ „Tests abschaltbar“). Konzepte: `option()`, CMake-Cache, `PROJECT_IS_TOP_LEVEL`. Fertig: ohne Angabe entstehen beide Testprogramme. Mit `-DBIB_BUILD_TESTS=OFF` in einem neuen Ordner `build/no-tests` entstehen nur App und `bib_core`, ohne `_deps/`. Ein kleines CMake-Projekt außerhalb des Repos, das dieses per `add_subdirectory` einbindet, baut keine Tests.

## 4. Dokumentation und Umgebung

- [x] 4.1 `CLAUDE.md` anpassen: Befehle, Pfade in Architektur und Konventionen, `BIB_BUILD_TESTS`, Tabelle der Abweichungen und Hinweis zur Umstellung entfernen. Fertig: jeder Befehl läuft wie beschrieben, keine alten Pfade mehr.
- [x] 4.2 Zeile „Ordner“ in `openspec/config.yaml` anpassen und PFL sowie C++ Core Guidelines als verbindlich nennen. Fertig: `openspec validate --all` ohne Fehler.
- [x] 4.3 Pfade in den offenen Änderungen `add-domain-validation-storage`, `add-library-services` und `add-desktop-ui` anpassen, auch in OE-4.11 von `add-desktop-ui`. Bereits erledigte Tasks bleiben unverändert. Fertig: Suche nach `core/include`, `core/src` und `app/src` zeigt nur neue Pfade oder erledigte Tasks.
- [ ] 4.4 In CLion die Build-Ordner der CMake-Profile auf `build/clion-debug` und `build/debug-sanitizer` stellen, dann die alten Ordner `cmake-build-*` löschen. Fertig: CLion baut und startet die Tests, im Hauptordner liegt kein `cmake-build-*` mehr.

## 5. Abschluss

- [x] 5.1 Hauptordner prüfen (→ „Hauptordner“). Fertig: `git ls-tree -d --name-only HEAD` zeigt nur die in der Spec genannten Ordner.
- [ ] 5.2 Pull Request öffnen. Fertig: alle Prüfungen auf macOS und Windows grün, Abdeckung jeweils mindestens 80 %, verschobene Quelldateien erscheinen als umbenannt.
