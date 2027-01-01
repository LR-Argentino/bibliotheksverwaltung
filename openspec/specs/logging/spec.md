# logging Specification

## Purpose

Hält bei Bedarf fest, wie lange Suche, Tagesbericht, Laden und Speichern dauern und wie viele Treffer sie liefern, ohne dass ein Debugger nötig ist.

## Requirements

### Requirement: Optionale Protokollierung
`Logger` SHALL Suche, Tagesbericht, Laden und Speichern optional in die Logdatei `protokoll.log` neben dem Ordner `daten/` protokollieren. Er bietet `setEnabled(on)` und `log(operation, hits, duration)` und hält Aufruf, Trefferzahl und Laufzeit fest.

#### Scenario: Protokollierung eingeschaltet
- **WHEN** die Protokollierung eingeschaltet ist und eine Suche, ein Tagesbericht, ein Laden oder ein Speichern läuft
- **THEN** enthält die Logdatei einen Eintrag mit Aufruf, Trefferzahl und Laufzeit

#### Scenario: Protokollierung ausgeschaltet
- **WHEN** die Protokollierung ausgeschaltet ist
- **THEN** wird nichts in die Logdatei geschrieben

### Requirement: Einschalten ohne Debugger
Die Protokollierung MUST ohne Debugger einschaltbar sein, über die Umgebungsvariable `BIB_LOG=1` beim Start.

#### Scenario: Programm normal gestartet
- **WHEN** das Programm ohne Debugger und mit `BIB_LOG=1` gestartet wird
- **THEN** ist die Protokollierung eingeschaltet
