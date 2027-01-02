#include <chrono>
#include <optional>

#include <QDateTime>
#include <QLabel>
#include <QListWidget>
#include <QObject>
#include <QStackedWidget>
#include <QStatusBar>
#include <QtTest>

#include "DialogRobot.hpp"
#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/BookView.hpp"
#include "bib/app/LoanView.hpp"
#include "bib/app/MainWindow.hpp"
#include "bib/app/MemberView.hpp"

using bib::app::MainWindow;
using View = MainWindow::View;

namespace {
    // Zeitpunkt, an dem die Uhr dieses Rechners den 21.12.2026, 14:28 Uhr zeigt.
    std::chrono::sys_seconds savedTime() {
        const QDateTime local(QDate(2026, 12, 21), QTime(14, 28));
        return std::chrono::sys_seconds(std::chrono::seconds(local.toSecsSinceEpoch()));
    }

    // Eine leere Bibliothek, die nur im Arbeitsspeicher liegt.
    struct Library {
        bib::MemoryStorage storage{savedTime};
        bib::LibraryService service{storage, savedTime};
    };

    QListWidget& navigation(const MainWindow& window) {
        return *window.findChild<QListWidget*>("navigation");
    }

    // Überschrift der Ansicht, die gerade zu sehen ist.
    QString shownHeading(const MainWindow& window) {
        const auto* views = window.findChild<QStackedWidget*>("views");
        return views->currentWidget()->findChild<QLabel*>("heading")->text();
    }

    QString statusText(const MainWindow& window) {
        return window.findChild<QLabel*>("lastSaved")->text();
    }
}

class MainWindowTest : public QObject {
    Q_OBJECT

private slots:
    void offersExactlyFourViews() {
        Library library;
        const MainWindow window(library.service, savedTime);

        QStringList entries;
        for (int row = 0; row < navigation(window).count(); ++row) {
            entries << navigation(window).item(row)->text();
        }
        QCOMPARE(entries, QStringList({"Ausleihe & Rückgabe", "Bücher", "Ausleihende", "Tagesbericht"}));
    }

    void startsWithLoanView() {
        Library library;
        const MainWindow window(library.service, savedTime);
        QCOMPARE(shownHeading(window), "Ausleihe & Rückgabe");
        QCOMPARE(navigation(window).currentItem()->text(), "Ausleihe & Rückgabe");
    }

    void clickInNavigationOpensView_data() {
        QTest::addColumn<int>("row");
        QTest::addColumn<QString>("heading");
        QTest::newRow("Bücher") << 1 << "Bücher";
        QTest::newRow("Ausleihende") << 2 << "Ausleihende";
        QTest::newRow("Tagesbericht") << 3 << "Tagesbericht";
    }

    void clickInNavigationOpensView() {
        QFETCH(int, row);
        QFETCH(QString, heading);
        Library library;
        MainWindow window(library.service, savedTime);
        window.show();

        QListWidget& list = navigation(window);
        QTest::mouseClick(list.viewport(), Qt::LeftButton, Qt::NoModifier,
                          list.visualItemRect(list.item(row)).center());
        QCOMPARE(shownHeading(window), heading);
    }

    void showViewAlsoSelectsNavigationEntry() {
        Library library;
        MainWindow window(library.service, savedTime);

        window.showView(View::Books);
        QCOMPARE(shownHeading(window), "Bücher");
        QCOMPARE(navigation(window).currentItem()->text(), "Bücher");

        window.showView(View::Loans);
        QCOMPARE(shownHeading(window), "Ausleihe & Rückgabe");
        QCOMPARE(navigation(window).currentItem()->text(), "Ausleihe & Rückgabe");
    }

    void showsThatNothingWasSavedYet() {
        Library library;
        const MainWindow window(library.service, savedTime);
        QCOMPARE(statusText(window), "Noch nicht gespeichert");
    }

    void showsTimeOfExistingDataAtStart() {
        Library library;
        QVERIFY(library.service.addMember({"Lena", "Hoffmann", "lena.h@example.de"}).ok());
        const MainWindow window(library.service, savedTime);
        QCOMPARE(statusText(window), "Gespeichert: 21.12.2026, 14:28");
    }

    void updateStatusBarShowsNewTime() {
        Library library;
        MainWindow window(library.service, savedTime);

        window.updateStatusBar(savedTime() + std::chrono::minutes(5));
        QCOMPARE(statusText(window), "Gespeichert: 21.12.2026, 14:33");

        window.updateStatusBar(std::nullopt);
        QCOMPARE(statusText(window), "Noch nicht gespeichert");
    }

    void statusShowsTimeAfterChange() {
        Library library;
        MainWindow window(library.service, savedTime);
        window.show();
        window.showView(View::Members);
        QCOMPARE(statusText(window), "Noch nicht gespeichert");

        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QTest::keyClicks(dialog.findChild<QLineEdit*>("firstName"), "Lena");
            QTest::keyClicks(dialog.findChild<QLineEdit*>("lastName"), "Hoffmann");
            QTest::keyClicks(dialog.findChild<QLineEdit*>("email"), "lena.h@example.de");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(*window.findChild<bib::app::MemberView*>(), "add");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(statusText(window), "Gespeichert: 21.12.2026, 14:28");
    }

    // Die Detailspalte eines Buchs nennt die Person. Ein neuer Name muss dort ankommen.
    void changedMemberAppearsInBookDetails() {
        Library library;
        QVERIFY(library.service.addMember({"Lena", "Hoffmann", "lena.h@example.de"}).ok());
        QVERIFY(library.service.addBook({"9783522202107", "Momo", "Michael Ende", "1973"}).ok());
        QVERIFY(library.service.lendBook(1, 1).ok());
        MainWindow window(library.service, savedTime);
        window.show();
        window.showView(View::Books);
        const auto& books = *window.findChild<bib::app::BookView*>();
        clickRow(books, 0);
        QVERIFY(detailTexts(books).join(' ').contains("Lena Hoffmann"));

        window.showView(View::Members);
        const auto& members = *window.findChild<bib::app::MemberView*>();
        clickRow(members, 0);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            auto* lastName = dialog.findChild<QLineEdit*>("lastName");
            lastName->selectAll();
            QTest::keyClicks(lastName, "Lange");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(members, "edit");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QVERIFY(detailTexts(books).join(' ').contains("Lena Lange"));
    }

    // Eine Ausleihe ändert den Speicherzeitpunkt und die Detailspalte des Buchs.
    void loanUpdatesStatusAndOtherViews() {
        std::chrono::sys_seconds now = savedTime();
        const bib::Clock clock = [&now] { return now; };
        bib::MemoryStorage storage(clock);
        bib::LibraryService service(storage, clock);
        QVERIFY(service.addMember({"Lena", "Hoffmann", "lena.h@example.de"}).ok());
        QVERIFY(service.addBook({"9783522202107", "Momo", "Michael Ende", "1973"}).ok());
        MainWindow window(service, clock);
        window.show();
        const auto& books = *window.findChild<bib::app::BookView*>();
        tableOf(books).selectModelRow(0);

        now += std::chrono::minutes(5);
        const auto& loans = *window.findChild<bib::app::LoanView*>();
        QTest::keyClicks(loans.findChild<QLineEdit*>("lendMemberId"), "1");
        QTest::keyClicks(loans.findChild<QLineEdit*>("lendBookId"), "1");
        DialogRobot robot;
        clickButtonOf(loans, "lend");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(statusText(window), "Gespeichert: 21.12.2026, 14:33");
        QVERIFY(detailTexts(books).join(' ').contains("Lena Hoffmann"));
    }

    void statusIsPartOfStatusBar() {
        Library library;
        const MainWindow window(library.service, savedTime);
        QVERIFY(window.findChild<QStatusBar*>()->findChild<QLabel*>("lastSaved") != nullptr);
    }
};

int runMainWindowTest(const QStringList& arguments) {
    MainWindowTest test;
    return QTest::qExec(&test, arguments);
}

#include "MainWindowTest.moc"
