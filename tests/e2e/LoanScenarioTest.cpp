#include <chrono>


#include <QObject>
#include <QtTest>

#include "DialogRobot.hpp"
#include "ScenarioProgram.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/app/BookTableModel.hpp"

using BookColumn = bib::app::BookTableModel::Column;

namespace {
    // "Der Process" (B-00001) ist an Lena Hoffmann (A-0001) ausgeliehen, "Momo" (B-00002) ist verfügbar.
    bool startWithLibrary(ScenarioProgram& program) {
        return program.prepare({{"9783150096765", "Der Process", "Franz Kafka", "1925"},
                                {"9783522202107", "Momo", "Michael Ende", "1973"}},
                               {{"Lena", "Hoffmann", "lena.h@example.de"}, {"Tom", "Yilmaz", "tom.yilmaz@example.de"}},
                               {{.memberId = 1, .bookId = 1}})
               && program.start();
    }

    QStringList shownStatus(const ScenarioProgram& program) {
        return shownColumn(program.openBooks(), static_cast<int>(BookColumn::Status));
    }

    const QStringList firstLoan{"14:28", "Ausleihe", "Der Process · B-00001", "Lena Hoffmann (A-0001)"};

    // Bestand und Tagesliste sind noch wie nach startWithLibrary().
    void verifyNothingBooked(const ScenarioProgram& program) {
        QCOMPARE(shownStatus(program), QStringList({"Ausgeliehen", "Verfügbar"}));
        const auto& loans = program.openLoans();
        QCOMPARE(tableOf(loans).model()->rowCount(), 1);
        QCOMPARE(shownRow(loans, 0), firstLoan);
    }
}

// Szenarien E3 bis E7 und E13: Ausleihe und Rückgabe.
class LoanScenarioTest : public QObject {
    Q_OBJECT

private slots:
    void e3LendsBook() {
        ScenarioProgram program;
        QVERIFY(startWithLibrary(program));
        program.advanceClock(std::chrono::minutes(5));
        const auto& loans = program.openLoans();

        fill(loans, "lendMemberId", "A-0002");
        fill(loans, "lendBookId", "B-00002");
        QVERIFY(previewTexts(loans, "lendMemberId").contains("Tom Yilmaz"));
        QVERIFY(previewTexts(loans, "lendBookId").contains("Momo"));
        DialogRobot robot;
        clickButtonOf(loans, "lend");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(tableOf(loans).model()->rowCount(), 2);
        QCOMPARE(shownRow(loans, 0), QStringList({"14:33", "Ausleihe", "Momo · B-00002", "Tom Yilmaz (A-0002)"}));
        QCOMPARE(shownStatus(program), QStringList({"Ausgeliehen", "Ausgeliehen"}));
    }

    void e4RejectsSecondLoan() {
        ScenarioProgram program;
        QVERIFY(startWithLibrary(program));
        const auto& loans = program.openLoans();

        fill(loans, "lendMemberId", "A-0002");
        fill(loans, "lendBookId", "B-00001");
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "‚Der Process‘ (B-00001) ist bereits ausgeliehen: an Lena Hoffmann (A-0001) seit 21.12.2026.");
            clickButton(dialog, "OK");
        });
        clickButtonOf(loans, "lend");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        verifyNothingBooked(program);
    }

    void e5ReturnsBook() {
        ScenarioProgram program;
        QVERIFY(startWithLibrary(program));
        program.advanceClock(std::chrono::minutes(5));
        const auto& loans = program.openLoans();

        fill(loans, "returnBookId", "B-00001");
        DialogRobot robot;
        clickButtonOf(loans, "return");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(tableOf(loans).model()->rowCount(), 2);
        QCOMPARE(shownRow(loans, 0),
                 QStringList({"14:33", "Rückgabe", "Der Process · B-00001", "Lena Hoffmann (A-0001)"}));
        QCOMPARE(shownStatus(program), QStringList({"Verfügbar", "Verfügbar"}));
    }

    void e6RejectsReturnOfAvailableBook() {
        ScenarioProgram program;
        QVERIFY(startWithLibrary(program));
        const auto& loans = program.openLoans();

        fill(loans, "returnBookId", "B-00002");
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "‚Momo‘ ist nicht ausgeliehen und kann nicht zurückgegeben werden.");
            clickButton(dialog, "OK");
        });
        clickButtonOf(loans, "return");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        verifyNothingBooked(program);
    }

    void e7ReportsUnknownBookId() {
        ScenarioProgram program;
        QVERIFY(startWithLibrary(program));
        const auto& loans = program.openLoans();

        fill(loans, "lendMemberId", "A-0002");
        fill(loans, "lendBookId", "B-09999");
        QCOMPARE(previewTexts(loans, "lendBookId"), QStringList());
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "Zur Buch-ID ‚B-09999‘ existiert kein Buch. Bitte die Eingabe prüfen.");
            clickButton(dialog, "OK");
        });
        clickButtonOf(loans, "lend");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        verifyNothingBooked(program);
    }

    void e13RejectsMemberIdAsBookId() {
        ScenarioProgram program;
        QVERIFY(startWithLibrary(program));
        const auto& loans = program.openLoans();

        fill(loans, "lendMemberId", "A-0002");
        fill(loans, "lendBookId", "A-0042");
        QVERIFY(isMarked(loans, "lendBookId"));
        QCOMPARE(shownError(loans, "lendBookId"),
                 "‚A-0042‘ ist eine Ausweis-Nr. Bitte geben Sie eine Buch-ID ein (B-…).");

        // Der Knopf bleibt anklickbar, bucht aber nichts und öffnet keinen Dialog.
        DialogRobot robot;
        clickButtonOf(loans, "lend");
        QVERIFY(robot.sawExactlyExpectedDialogs());
        QVERIFY(isMarked(loans, "lendBookId"));
        verifyNothingBooked(program);
    }
};

int runLoanScenarioTest(const QStringList& arguments) {
    LoanScenarioTest test;
    return QTest::qExec(&test, arguments);
}

#include "LoanScenarioTest.moc"
