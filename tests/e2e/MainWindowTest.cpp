#include <chrono>
#include <optional>

#include <QDateTime>
#include <QLabel>
#include <QListWidget>
#include <QObject>
#include <QStackedWidget>
#include <QStatusBar>
#include <QtTest>

#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/MainWindow.hpp"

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
        const Library library;
        const MainWindow window(library.service);

        QStringList entries;
        for (int row = 0; row < navigation(window).count(); ++row) {
            entries << navigation(window).item(row)->text();
        }
        QCOMPARE(entries, QStringList({"Ausleihe & Rückgabe", "Bücher", "Ausleihende", "Tagesbericht"}));
    }

    void startsWithLoanView() {
        const Library library;
        const MainWindow window(library.service);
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
        const Library library;
        MainWindow window(library.service);
        window.show();

        QListWidget& list = navigation(window);
        QTest::mouseClick(list.viewport(), Qt::LeftButton, Qt::NoModifier,
                          list.visualItemRect(list.item(row)).center());
        QCOMPARE(shownHeading(window), heading);
    }

    void showViewAlsoSelectsNavigationEntry() {
        const Library library;
        MainWindow window(library.service);

        window.showView(View::Books);
        QCOMPARE(shownHeading(window), "Bücher");
        QCOMPARE(navigation(window).currentItem()->text(), "Bücher");

        window.showView(View::Loans);
        QCOMPARE(shownHeading(window), "Ausleihe & Rückgabe");
        QCOMPARE(navigation(window).currentItem()->text(), "Ausleihe & Rückgabe");
    }

    void showsThatNothingWasSavedYet() {
        const Library library;
        const MainWindow window(library.service);
        QCOMPARE(statusText(window), "Noch nicht gespeichert");
    }

    void showsTimeOfExistingDataAtStart() {
        Library library;
        QVERIFY(library.service.addMember({"Lena", "Hoffmann", "lena.h@example.de"}).ok());
        const MainWindow window(library.service);
        QCOMPARE(statusText(window), "Gespeichert: 21.12.2026, 14:28");
    }

    void updateStatusBarShowsNewTime() {
        const Library library;
        MainWindow window(library.service);

        window.updateStatusBar(savedTime() + std::chrono::minutes(5));
        QCOMPARE(statusText(window), "Gespeichert: 21.12.2026, 14:33");

        window.updateStatusBar(std::nullopt);
        QCOMPARE(statusText(window), "Noch nicht gespeichert");
    }

    void statusIsPartOfStatusBar() {
        const Library library;
        const MainWindow window(library.service);
        QVERIFY(window.findChild<QStatusBar*>()->findChild<QLabel*>("lastSaved") != nullptr);
    }
};

int runMainWindowTest(const QStringList& arguments) {
    MainWindowTest test;
    return QTest::qExec(&test, arguments);
}

#include "MainWindowTest.moc"
