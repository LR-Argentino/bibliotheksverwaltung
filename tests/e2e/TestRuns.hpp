#ifndef BIBLIOTHEKSVERWALTUNG_TESTRUNS_HPP
#define BIBLIOTHEKSVERWALTUNG_TESTRUNS_HPP

#include <QStringList>

// Je Testklasse eine Funktion, die sie ausführt und die Anzahl der Fehler liefert.
// Jede ist in der .cpp-Datei ihrer Testklasse definiert und in main.cpp eingetragen.
int runEmptyWindowTest(const QStringList& arguments);
int runBookTableModelTest(const QStringList& arguments);
int runMemberTableModelTest(const QStringList& arguments);
int runTransactionTableModelTest(const QStringList& arguments);
int runSortableTableTest(const QStringList& arguments);
int runMainWindowTest(const QStringList& arguments);
int runStartupTest(const QStringList& arguments);
int runBookDialogTest(const QStringList& arguments);
int runMemberDialogTest(const QStringList& arguments);
int runBookViewTest(const QStringList& arguments);
int runMemberViewTest(const QStringList& arguments);
int runLoanViewTest(const QStringList& arguments);
int runReportViewTest(const QStringList& arguments);
int runThemeTest(const QStringList& arguments);
int runRecordScenarioTest(const QStringList& arguments);
int runLoanScenarioTest(const QStringList& arguments);
int runSearchReportScenarioTest(const QStringList& arguments);
int runPersistenceScenarioTest(const QStringList& arguments);

#endif //BIBLIOTHEKSVERWALTUNG_TESTRUNS_HPP
