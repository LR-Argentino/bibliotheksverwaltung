#include <QObject>
#include <QPushButton>
#include <QSpinBox>
#include <QtTest>

#include "DialogRobot.hpp"
#include "ScenarioProgram.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/app/BookTableModel.hpp"
#include "bib/app/MemberTableModel.hpp"

using BookColumn = bib::app::BookTableModel::Column;
using MemberColumn = bib::app::MemberTableModel::Column;

// Szenarien E1, E2 und E8: Datensätze verwalten.
class RecordScenarioTest : public QObject {
    Q_OBJECT

private slots:
    void e1ManagesBook() {
        ScenarioProgram program;
        QVERIFY(program.start());
        const auto& books = program.openBooks();
        QCOMPARE(shownColumn(books, static_cast<int>(BookColumn::Title)), QStringList());
        DialogRobot robot;

        robot.expect([](QDialog& dialog) {
            fill(dialog, "title", "Krabat");
            fill(dialog, "author", "Otfried Preussler");
            fill(dialog, "isbn", "978-3-522-20227-5");
            auto* year = dialog.findChild<QSpinBox*>("year");
            year->selectAll();
            QTest::keyClicks(year, "1971");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(books, "add");
        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownRow(books, 0),
                 QStringList({"B-00001", "Krabat", "Otfried Preussler", "9783522202275", "1971", "Verfügbar"}));

        clickRow(books, 0);
        robot.expect([](QDialog& dialog) {
            fill(dialog, "title", "Die kleine Hexe");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(books, "edit");
        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownColumn(books, static_cast<int>(BookColumn::Title)), QStringList({"Die kleine Hexe"}));

        clickRow(books, 0);
        robot.expect([](QDialog& dialog) { clickButton(dialog, "Löschen"); });
        clickButtonOf(books, "delete");
        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownColumn(books, static_cast<int>(BookColumn::Title)), QStringList());
    }

    void e2RejectsInvalidEmail() {
        ScenarioProgram program;
        QVERIFY(program.start());
        const auto& members = program.openMembers();

        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            // Nur die E-Mail ist falsch, also sperrt sie allein das Speichern.
            fill(dialog, "firstName", "Lena");
            fill(dialog, "lastName", "Hoffmann");
            fill(dialog, "email", "name@");
            QVERIFY(isMarked(dialog, "email"));
            QCOMPARE(shownError(dialog, "email"),
                     "Bitte geben Sie eine gültige E-Mail-Adresse ein, z. B. name@beispiel.de.");
            QVERIFY(!dialog.findChild<QPushButton*>("save")->isEnabled());
            clickButton(dialog, "Abbrechen");
        });
        clickButtonOf(members, "add");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownColumn(members, static_cast<int>(MemberColumn::Name)), QStringList());
    }

    void e8KeepsMemberWithOpenLoans() {
        ScenarioProgram program;
        QVERIFY(program.prepare({{"9783150096765", "Der Process", "Franz Kafka", "1925"},
                                 {"9783522202107", "Momo", "Michael Ende", "1973"}},
                                {{"Lena", "Hoffmann", "lena.h@example.de"}},
                                {{.memberId = 1, .bookId = 1}, {.memberId = 1, .bookId = 2}}));
        QVERIFY(program.start());
        const auto& members = program.openMembers();
        clickRow(members, 0);

        DialogRobot robot;
        robot.expect([](QDialog& dialog) { clickButton(dialog, "Löschen"); });
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "Lena Hoffmann (A-0001) hat noch 2 ausgeliehene Bücher. Bitte zuerst die Rückgabe buchen.");
            clickButton(dialog, "OK");
        });
        clickButtonOf(members, "delete");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownColumn(members, static_cast<int>(MemberColumn::Name)), QStringList({"Lena Hoffmann"}));
    }
};

int runRecordScenarioTest(const QStringList& arguments) {
    RecordScenarioTest test;
    return QTest::qExec(&test, arguments);
}

#include "RecordScenarioTest.moc"
