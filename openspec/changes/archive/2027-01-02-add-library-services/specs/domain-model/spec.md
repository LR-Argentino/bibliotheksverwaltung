# Spec Delta

## MODIFIED Requirements

### Requirement: Suchschlüssel einer Person
`searchKey` einer Person SHALL Vorname, Nachname und E-Mail in Suchform (→ „Suchform eines Textes“) enthalten. Vorname und Nachname MUST durch ein Leerzeichen getrennt sein, Nachname und E-Mail durch einen Zeilenumbruch. Er wird beim Laden und Ändern erzeugt und MUST NOT gespeichert werden.

#### Scenario: Suchschlüssel nach Änderung
- **WHEN** der Nachname einer Person geändert wird
- **THEN** enthält `searchKey` Vorname, neuen Nachnamen und E-Mail in Suchform

#### Scenario: Suchschlüssel nach dem Laden
- **WHEN** eine Person aus der Datei geladen wird
- **THEN** ist `searchKey` erzeugt, obwohl er nicht in der Datei steht

#### Scenario: Aufbau des Suchschlüssels
- **WHEN** Erika Mustermann mit der E-Mail „erika@example.org“ angelegt wird
- **THEN** besteht `searchKey` aus „erika mustermann“, einem Zeilenumbruch und „erika@example.org“
