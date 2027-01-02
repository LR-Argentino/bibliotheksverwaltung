#include <chrono>

#include <QComboBox>
#include <QLabel>
#include <QObject>
#include <QtTest>

#include "DialogRobot.hpp"
#include "ScenarioProgram.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/app/BookTableModel.hpp"
#include "bib/app/TransactionTableModel.hpp"

using BookColumn = bib::app::BookTableModel::Column;
using TransactionColumn = bib::app::TransactionTableModel::Column;

namespace {
    QStringList shownTitles(const QWidget& books) {
        return shownColumn(books, static_cast<int>(BookColumn::Title));
    }

    void search(const QWidget& books, const QString& term) {
        searchFieldOf(books).clear();
        // Anders als mit fill() sind hier auch Umlaute möglich.
        enterText(searchFieldOf(books), term);
    }

    // Wählt wie mit der Tastatur: Der Anfangsbuchstabe springt zum passenden Eintrag.
    void chooseStatus(const QWidget& books, Qt::Key firstLetter) {
        QTest::keyClick(books.findChild<QComboBox*>("statusFilter"), firstLetter);
    }
}

// Szenarien E9 und E10: Suche und Tagesbericht.
class SearchReportScenarioTest : public QObject {
    Q_OBJECT

private slots:
    void e9SearchesAndFilters() {
        ScenarioProgram program;
        QVERIFY(program.prepare({{"9783161484100", "Der Hobbit", "J. R. R. Tolkien", "1937"},
                                 {"9783161484100", "Das Silmarillion", "J. R. R. Tolkien", "1977"},
                                 {"9783161484100", "Zwei Äpfel", "Anna Becker", "2001"},
                                 {"9783522202107", "Momo", "Michael Ende", "1973"}},
                                {{"Lena", "Hoffmann", "lena.h@example.de"}},
                                {{.memberId = 1, .bookId = 2}, {.memberId = 1, .bookId = 4}}));
        QVERIFY(program.start());
        const auto& books = program.openBooks();

        search(books, "tolk");
        QCOMPARE(shownTitles(books), QStringList({"Der Hobbit", "Das Silmarillion"}));
        search(books, "ÄPFEL");
        QCOMPARE(shownTitles(books), QStringList({"Zwei Äpfel"}));

        chooseStatus(books, Qt::Key_A);
        QCOMPARE(books.findChild<QComboBox*>("statusFilter")->currentText(), "Ausgeliehen");
        QCOMPARE(shownTitles(books), QStringList());
        search(books, "tolk");
        QCOMPARE(shownTitles(books), QStringList({"Das Silmarillion"}));
        search(books, "");
        QCOMPARE(shownTitles(books), QStringList({"Das Silmarillion", "Momo"}));
    }

    void e10ShowsDailyReport() {
        ScenarioProgram program;
        QVERIFY(program.prepare({{"9783150096765", "Der Process", "Franz Kafka", "1925"},
                                 {"9783150093900", "Das Schloss", "Franz Kafka", "1926"},
                                 {"9783522202107", "Momo", "Michael Ende", "1973"}},
                                {{"Lena", "Hoffmann", "lena.h@example.de"}}));
        QVERIFY(program.start());
        const auto& loans = program.openLoans();
        DialogRobot robot;
        for (const QString bookId : {"B-00001", "B-00002", "B-00003"}) {
            fill(loans, "lendMemberId", "A-0001");
            fill(loans, "lendBookId", bookId);
            clickButtonOf(loans, "lend");
            program.advanceClock(std::chrono::minutes(1));
        }
        for (const QString bookId : {"B-00001", "B-00003"}) {
            fill(loans, "returnBookId", bookId);
            clickButtonOf(loans, "return");
            program.advanceClock(std::chrono::minutes(1));
        }
        QVERIFY(robot.sawExactlyExpectedDialogs());

        const auto& report = program.openReport();

        QCOMPARE(report.findChild<QLabel*>("lendCount")->text(), "3");
        QCOMPARE(report.findChild<QLabel*>("returnCount")->text(), "2");
        // Der neueste Vorgang steht oben.
        QCOMPARE(shownColumn(report, static_cast<int>(TransactionColumn::Type)),
                 QStringList({"Rückgabe", "Rückgabe", "Ausleihe", "Ausleihe", "Ausleihe"}));
        QCOMPARE(shownColumn(report, static_cast<int>(TransactionColumn::Book)),
                 QStringList({"Momo · B-00003", "Der Process · B-00001", "Momo · B-00003", "Das Schloss · B-00002",
                              "Der Process · B-00001"}));
    }
};

int runSearchReportScenarioTest(const QStringList& arguments) {
    SearchReportScenarioTest test;
    return QTest::qExec(&test, arguments);
}

#include "SearchReportScenarioTest.moc"
