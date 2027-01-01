# repositories Specification

## Purpose

Verwaltet Bücher, Personen und Vorgänge im Arbeitsspeicher und findet sie schnell über ID, Text, Status oder Tag.

## Requirements

### Requirement: Funktionen des BookRepository
`BookRepository` SHALL `add(book)`, `update(book)`, `remove(id)`, `findById(id)`, `search(query, status)` und `findByBorrower(memberId)` anbieten.

#### Scenario: Bücher einer Person
- **WHEN** eine Person zwei von drei Büchern ausgeliehen hat
- **THEN** liefert `findByBorrower` genau diese zwei Bücher

### Requirement: Funktionen des MemberRepository
`MemberRepository` SHALL `add(member)`, `update(member)`, `remove(id)`, `findById(id)` und `search(query)` anbieten.

#### Scenario: Person ändern und finden
- **WHEN** eine Person angelegt und ihr Nachname geändert wird
- **THEN** liefert `findById` die Person mit dem neuen Nachnamen

### Requirement: Funktionen des TransactionRepository
`TransactionRepository` SHALL `add(transaction)`, `findByDate(date)` und `lastLendOf(bookId)` anbieten.

#### Scenario: Vorgang hinzufügen
- **WHEN** ein Vorgang hinzugefügt wird
- **THEN** liefert `findByDate` ihn für seinen Tag

### Requirement: Sortierte Ablage
Jedes Repository SHALL seine Datensätze in je einem `std::vector` halten. Bücher und Personen sind nach ID sortiert. Neue IDs werden am Ende angehängt, sodass die Sortierung erhalten bleibt. Anlegen MUST O(1) amortisiert sein.

#### Scenario: Drei Bücher anlegen
- **WHEN** drei Bücher angelegt werden
- **THEN** haben sie die IDs 1, 2 und 3 und der Vektor ist sortiert

### Requirement: Suche über die ID
Die Suche über die ID SHALL als binäre Suche (`std::lower_bound`) in O(log n) erfolgen.

#### Scenario: Vorhandene IDs
- **WHEN** das erste, das letzte und ein mittleres Buch über die ID gesucht werden
- **THEN** werden sie jeweils gefunden

#### Scenario: Nicht vorhandene IDs
- **WHEN** eine gelöschte oder eine nie vergebene ID gesucht wird
- **THEN** wird nichts gefunden

### Requirement: Löschen ohne Wiederverwendung der ID
Löschen SHALL den Datensatz per binärer Suche finden und mit `erase` entfernen, O(n). Die ID MUST NOT erneut vergeben werden.

#### Scenario: Anlegen nach dem Löschen
- **WHEN** nach dem Löschen eines Buchs ein neues Buch angelegt wird
- **THEN** erhält es eine neue ID, die gelöschte wird nicht wiederverwendet

### Requirement: Unveränderliche Vorgänge
Vorgänge SHALL nur angehängt und nie geändert werden. Sie sind dadurch automatisch nach Zeitpunkt sortiert.

#### Scenario: Reihenfolge der Vorgänge
- **WHEN** nacheinander drei Vorgänge gebucht werden
- **THEN** stehen sie in der Reihenfolge ihrer Zeitpunkte und frühere Vorgänge sind unverändert

#### Scenario: Zurückgestellte Systemuhr
- **WHEN** die Systemuhr vor den Zeitpunkt des letzten Vorgangs zurückgestellt ist und ein Vorgang gebucht wird
- **THEN** erhält er den Zeitpunkt des letzten Vorgangs, die Sortierung bleibt erhalten

### Requirement: Textsuche
Die Textsuche SHALL als linearer Teilwortvergleich über `searchKey` erfolgen, O(n·m). Der Suchbegriff MUST vor dem Vergleich in dieselbe Suchform wie `searchKey` umgewandelt werden (→ domain-model, „Suchform eines Textes“). Groß- und Kleinschreibung MUST egal sein.

#### Scenario: Groß- und Kleinschreibung
- **WHEN** nach „tolk“ gesucht wird
- **THEN** wird „Tolkien“ gefunden

#### Scenario: Umlaute
- **WHEN** nach „äpfel“ gesucht wird
- **THEN** wird „ÄPFEL“ gefunden

#### Scenario: Eszett
- **WHEN** nach „strasse“ gesucht wird
- **THEN** wird „Straße“ gefunden

### Requirement: Durchsuchte Felder
Die Suche SHALL Datensätze direkt über ihre ID finden und Textfelder nach Teilbegriffen durchsuchen: bei Büchern Titel, Autor, ISBN und Buch-ID, bei Personen Name, Ausweis-Nr. und E-Mail.

#### Scenario: Buch über jedes Feld finden
- **WHEN** nach einem Teil von Titel, Autor oder ISBN oder nach der Buch-ID gesucht wird
- **THEN** wird das Buch jeweils gefunden

#### Scenario: Person über jedes Feld finden
- **WHEN** nach einem Teil von Name oder E-Mail oder nach der Ausweis-Nr. gesucht wird
- **THEN** wird die Person jeweils gefunden

#### Scenario: Person über den vollen Namen finden
- **WHEN** nach „Lena Hoffmann“ gesucht wird
- **THEN** wird die Person mit Vorname „Lena“ und Nachname „Hoffmann“ gefunden

#### Scenario: Zahl als Suchbegriff
- **WHEN** nach „1042“ gesucht wird
- **THEN** erscheinen das Buch B-01042 und alle Bücher, deren ISBN „1042“ enthält

#### Scenario: ISBN mit Bindestrichen
- **WHEN** nach „978-3“ gesucht wird
- **THEN** werden Bücher gefunden, deren ISBN „9783“ enthält

### Requirement: Statusfilter
Bei Büchern SHALL derselbe Durchlauf auch den Statusfilter prüfen, O(n).

#### Scenario: Leere Suche mit Statusfilter
- **WHEN** mit leerem Suchbegriff und Statusfilter „ausgeliehen“ gesucht wird
- **THEN** enthält das Ergebnis nur ausgeliehene Bücher

### Requirement: Vorgänge eines Tages
Die Vorgänge eines Tages SHALL mit `std::lower_bound` und `std::upper_bound` gefunden und gezählt werden, O(log n + k). Für die Tagesgrenzen gilt die Ortszeit.

#### Scenario: Tagesgrenze
- **WHEN** Vorgänge um 23:59:59 und um 00:00:00 gebucht wurden
- **THEN** wird jeder dem richtigen Tag zugeordnet

#### Scenario: Tag ohne Vorgänge
- **WHEN** an einem Tag nichts gebucht wurde
- **THEN** ist die Liste leer

### Requirement: Ausleihen einer Person
Die Ausleihen einer Person SHALL in einem linearen Durchlauf über `borrowerId` gefunden werden, O(n).

#### Scenario: Person ohne Ausleihen
- **WHEN** eine Person nichts ausgeliehen hat
- **THEN** ist die Liste leer

### Requirement: Letzte Ausleihe eines Buchs
„Ausgeliehen seit“ SHALL über eine Rückwärtssuche nach der letzten Ausleihe des Buchs ermittelt werden (`lastLendOf`).

#### Scenario: Zweimal ausgeliehen
- **WHEN** ein Buch zweimal ausgeliehen wurde
- **THEN** liefert `lastLendOf` den Zeitpunkt der zweiten Ausleihe

#### Scenario: Nie ausgeliehen
- **WHEN** ein Buch nie ausgeliehen wurde
- **THEN** liefert `lastLendOf` kein Ergebnis

### Requirement: Verworfene Datenstrukturen
Die Repositories MUST NOT `std::map`, `std::unordered_map`, einen invertierten Index, einen Trigramm-Index oder ein Suffix-Array verwenden.

#### Scenario: Durchsicht des Codes
- **WHEN** die Repositories im Review durchgesehen werden
- **THEN** kommt keine der verworfenen Datenstrukturen vor
