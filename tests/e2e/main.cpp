#include <algorithm>
#include <array>
#include <string>
#include <string_view>

#include <QApplication>
#include <QStringList>
#include <QtLogging>

#include "TestRuns.hpp"
#include "bib/app/Theme.hpp"

namespace {
    struct TestRun {
        std::string_view name;
        int (*run)(const QStringList& arguments);
    };

    constexpr std::array testRuns{
        TestRun{"EmptyWindowTest", runEmptyWindowTest},
        TestRun{"BookTableModelTest", runBookTableModelTest},
        TestRun{"MemberTableModelTest", runMemberTableModelTest},
        TestRun{"TransactionTableModelTest", runTransactionTableModelTest},
        TestRun{"SortableTableTest", runSortableTableTest},
        TestRun{"MainWindowTest", runMainWindowTest},
        TestRun{"StartupTest", runStartupTest},
        TestRun{"BookDialogTest", runBookDialogTest},
        TestRun{"MemberDialogTest", runMemberDialogTest},
        TestRun{"BookViewTest", runBookViewTest},
        TestRun{"MemberViewTest", runMemberViewTest},
        TestRun{"LoanViewTest", runLoanViewTest},
        TestRun{"ReportViewTest", runReportViewTest},
        TestRun{"ThemeTest", runThemeTest},
        TestRun{"RecordScenarioTest", runRecordScenarioTest},
        TestRun{"LoanScenarioTest", runLoanScenarioTest},
        TestRun{"SearchReportScenarioTest", runSearchReportScenarioTest},
        TestRun{"PersistenceScenarioTest", runPersistenceScenarioTest},
    };
}

// Aufruf: e2e_tests <Testklasse> [Argumente für Qt Test]
int main(int argc, char* argv[]) {
    const QApplication app(argc, argv);

    // Wie in der App, damit die Tests dieselbe Oberfläche bedienen.
    bib::app::applyTheme();

    QStringList arguments = QApplication::arguments();
    if (arguments.size() < 2) {
        qCritical("Aufruf: e2e_tests <Testklasse> [Argumente für Qt Test]");
        return 1;
    }

    // Übrig bleiben der Programmname und die Argumente, die Qt Test selbst auswertet.
    const std::string name = arguments.takeAt(1).toStdString();
    const auto found = std::ranges::find(testRuns, name, &TestRun::name);
    if (found == testRuns.end()) {
        qCritical("Unbekannte Testklasse: %s", name.c_str());
        return 1;
    }
    return found->run(arguments);
}
