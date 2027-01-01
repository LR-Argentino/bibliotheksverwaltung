# Tasks

**Lernmodus (gilt für /opsx:apply):** Die KI erklärt den Task, schlägt Testfälle vor und prüft meinen Code (Review). Produktivcode schreibt sie nur, wenn ich ausdrücklich darum bitte, und erklärt ihn dann Zeile für Zeile. Wird ein Fehler gefunden, entsteht zuerst ein Test, der ihn nachweist, dann die Behebung.

**Fertig-Kriterium:** „rot“ = der Test läuft (oder kompiliert nur wegen des fehlenden Codes nicht) und scheitert aus dem erwarteten Grund. „grün“ = der Test und alle vorherigen Tests bestehen.

Alle Tests: isoliert mit `MemoryStorage`, Aufbau Arrange–Act–Assert, Fälle aus Äquivalenzklassen und Grenzwertanalyse (→ library-service „Unit-Tests der Anwendungslogik“).

## 1. Vorbereitung

- [x] 1.1 OE-3.1 bis OE-3.11 entscheiden und in design.md eintragen, betroffene Specs anpassen. Fertig: keine Zeile mehr offen.
- [x] 1.2 Feature-Branch `add-library-services` anlegen. Fertig: `git branch --show-current` zeigt ihn.

## 2. BookRepository (repositories)

- [x] 2.1 Test schreiben: drei Bücher anlegen (→ „Sortierte Ablage“). Fertig: rot.
- [x] 2.2 `add(book)` umsetzen. Fertig: grün.
- [x] 2.3 Test schreiben: erstes, letztes, mittleres, gelöschtes und nie vergebenes Buch (→ „Suche über die ID“). Fertig: rot.
- [x] 2.4 `findById(id)` umsetzen. Fertig: grün.
- [x] 2.5 Test schreiben: Ändern, Löschen, Anlegen nach dem Löschen (→ „Löschen ohne Wiederverwendung der ID“). Fertig: rot.
- [x] 2.6 `update(book)` und `remove(id)` umsetzen. Fertig: grün.
- [x] 2.7 Test schreiben: „tolk“, „äpfel“, „strasse“, jedes durchsuchte Feld (→ „Textsuche“, „Durchsuchte Felder“). Fertig: rot.
- [x] 2.8 Textsuche in `search(query, status)` umsetzen. Fertig: grün.
- [x] 2.9 Test schreiben: leere Suche mit Statusfilter (→ „Statusfilter“). Fertig: rot.
- [x] 2.10 Statusfilter im selben Durchlauf ergänzen. Fertig: grün.
- [x] 2.11 Test schreiben: Person mit zwei Büchern und ohne Bücher (→ „Bücher einer Person“, „Ausleihen einer Person“). Fertig: rot.
- [x] 2.12 `findByBorrower(memberId)` umsetzen. Fertig: grün.

## 3. MemberRepository (repositories)

- [x] 3.1 Test schreiben: Anlegen, Ändern, Löschen, Finden (→ „Funktionen des MemberRepository“). Fertig: rot.
- [x] 3.2 `add`, `update`, `remove` und `findById` umsetzen. Fertig: grün.
- [x] 3.3 Test schreiben: Suche über Name, Ausweis-Nr. und E-Mail (→ „Person über jedes Feld finden“). Fertig: rot.
- [x] 3.4 `search(query)` umsetzen. Fertig: grün.
- [x] 3.5 Test schreiben: Suche nach dem vollen Namen, kein Treffer über Name und E-Mail hinweg (→ „Person über den vollen Namen finden“, OE-3.12). Fertig: rot.
- [x] 3.6 `searchKey` von `Member` anpassen (→ domain-model „Suchschlüssel einer Person“). Fertig: grün.

## 4. TransactionRepository (repositories)

- [x] 4.1 Test schreiben: Reihenfolge, 23:59:59 und 00:00:00, Tag ohne Vorgänge, zurückgestellte Uhr (→ „Unveränderliche Vorgänge“, „Vorgänge eines Tages“). Fertig: rot.
- [x] 4.2 `add(transaction)` und `findByDate(date)` umsetzen. Fertig: grün.
- [x] 4.3 Test schreiben: zweimal und nie ausgeliehenes Buch (→ „Letzte Ausleihe eines Buchs“). Fertig: rot.
- [x] 4.4 `lastLendOf(bookId)` umsetzen. Fertig: grün.
- [x] 4.5 Review: keine verworfene Datenstruktur im Code (→ „Verworfene Datenstrukturen“). Fertig: im Review bestätigt.

## 5. Tagesbericht und Protokollierung

- [x] 5.1 Test schreiben: 3 Ausleihen und 2 Rückgaben, gelöschtes Buch (→ report-service „Tagesbericht erstellen“). Fertig: rot.
- [x] 5.2 `createDailyReport(date)` umsetzen. Fertig: grün.
- [x] 5.3 Test schreiben: Protokollierung ein- und ausgeschaltet (→ logging „Optionale Protokollierung“). Fertig: rot.
- [x] 5.4 `setEnabled(on)` und `log(operation, hits, duration)` umsetzen. Fertig: grün.
- [x] 5.5 Test schreiben: Einschalten gemäß OE-3.4 (→ „Einschalten ohne Debugger“). Fertig: rot.
- [x] 5.6 Einschalten umsetzen. Fertig: grün.

## 6. Bücher und Ausleihende in LibraryService

- [x] 6.1 Test schreiben: Buch anlegen, ungültige Eingabe, gleiche ISBN, sofortiges Speichern (→ „Ablauf jedes Anwendungsfalls“, „Mehrere Exemplare“). Fertig: rot.
- [x] 6.2 `addBook(input)` umsetzen. Fertig: grün.
- [x] 6.3 Test schreiben: Buch ändern und löschen, `NotFound`, ausgeliehenes Buch löschen mit Meldung (→ „Bücher verwalten“, „Ausgeliehene Bücher nicht löschen“). Fertig: rot.
- [x] 6.4 `updateBook(id, input)` und `deleteBook(id)` umsetzen. Fertig: grün.
- [x] 6.5 Test schreiben: Person anlegen, ändern, löschen, `HasOpenLoans` mit Meldung (→ „Ausleihende verwalten“, „Personen mit offenen Ausleihen nicht löschen“). Fertig: rot.
- [x] 6.6 `addMember(input)`, `updateMember(id, input)` und `deleteMember(id)` umsetzen. Fertig: grün.

## 7. Ausleihe, Rückgabe und Auskünfte

- [ ] 7.1 Test schreiben: verfügbares und verliehenes Buch, unbekannte IDs, Meldungen (→ „Ausleihe buchen“, „Nur verfügbare Bücher ausleihen“, „Buch und Person müssen existieren“). Fertig: rot.
- [ ] 7.2 `lendBook(memberId, bookId)` umsetzen. Fertig: grün.
- [ ] 7.3 Test schreiben: Rückgabe eines ausgeliehenen und eines verfügbaren Buchs, Meldung (→ „Rückgabe buchen“, „Nur ausgeliehene Bücher zurückgeben“). Fertig: rot.
- [ ] 7.4 `returnBook(bookId)` umsetzen. Fertig: grün.
- [ ] 7.5 Test schreiben: Suche, Ausleihen einer Person, Ausleihdatum, Bericht, Speicherzeitpunkt (→ „Suche anbieten“, „Auskünfte anbieten“, „Vorgänge bleiben erhalten“). Fertig: rot.
- [ ] 7.6 Such- und Auskunftsfunktionen umsetzen. Fertig: grün.
- [ ] 7.7 Test schreiben: Datum 30.02.2026, Suchbegriff leer, 100 und 101 Zeichen (→ input-validation „Datum prüfen“, „Suchbegriff prüfen“). Fertig: rot.
- [ ] 7.8 Prüfung von Datum und Suchbegriff umsetzen. Fertig: grün.
- [ ] 7.9 Test schreiben: Laden, einzelner Datensatz, Prüfung vorab, Speicherzeitpunkt nach Neustart (→ „Bestand laden“, „Einzelne Datensätze abfragen“, „Eingaben vorab prüfen“, „Auskünfte anbieten“). Fertig: rot.
- [ ] 7.10 `load()`, `findBook(id)`, `findMember(id)`, `validateBook(input)` und `validateMember(input)` umsetzen. Fertig: grün.
- [ ] 7.11 Test schreiben: Suche, Tagesbericht, Laden und Speichern über `LibraryService` mit ein- und ausgeschaltetem `Logger` (→ logging „Optionale Protokollierung“, OE-3.6). Fertig: rot.
- [ ] 7.12 `Logger` in `LibraryService` anschließen. Fertig: grün.

## 8. Fehlerfälle

- [ ] 8.1 Test schreiben: Ausleihe mit `FailingStorage`, auch wenn erst die zweite Datei scheitert (→ „Rücknahme bei Speicherfehler“). Fertig: rot.
- [ ] 8.2 Rücknahme umsetzen. Fertig: grün.
- [ ] 8.3 Test schreiben: unerwartete Ausnahme und Meldung (→ „Unerwartete Ausnahmen“, „Meldung bei internem Fehler“). Fertig: rot.
- [ ] 8.4 Abfangen und Umwandeln in `InternalError` umsetzen. Fertig: grün.

## 9. Abschluss

- [ ] 9.1 Prüfen, dass jeder `ErrorCode` einen auslösenden Test hat (→ „Jeder Fehlercode ist getestet“). Fertig: Liste im Pull Request, fehlende Tests ergänzt.
- [ ] 9.2 Suche mit einigen tausend Büchern lokal messen (→ „Antwortzeiten“). Fertig: unter 1 s.
- [ ] 9.3 Pull Request öffnen. Fertig: alle Prüfungen grün, Abdeckung mindestens 80 %.
