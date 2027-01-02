#include <chrono>
#include <memory>

#include <QComboBox>
#include <QDateEdit>
#include <QDateTime>
#include <QGuiApplication>
#include <QImage>
#include <QListWidget>
#include <QObject>
#include <QSpinBox>
#include <QStyleHints>
#include <QtTest>

#include "DialogRobot.hpp"
#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/BookDialog.hpp"
#include "bib/app/BookView.hpp"
#include "bib/app/LoanView.hpp"
#include "bib/app/MainWindow.hpp"

using bib::app::MainWindow;
using View = MainWindow::View;

namespace {
    std::chrono::sys_seconds fixedTime() {
        const QDateTime local(QDate(2026, 12, 21), QTime(14, 28));
        return std::chrono::sys_seconds(std::chrono::seconds(local.toSecsSinceEpoch()));
    }

    // Buch 1 ist ausgeliehen, Buch 2 wurde zurückgegeben.
    struct Library {
        Library() {
            ready = service.addMember({"Lena", "Hoffmann", "lena.h@example.de"}).ok()
                && service.addBook({"9783150096765", "Der Process", "Franz Kafka", "1925"}).ok()
                && service.addBook({"9783522202107", "Momo", "Michael Ende", "1973"}).ok()
                && service.lendBook(1, 1).ok() && service.lendBook(1, 2).ok() && service.returnBook(2).ok();
        }

        bib::MemoryStorage storage{fixedTime};
        bib::LibraryService service{storage, fixedTime};
        bool ready = false;
    };

    // So viele Bildpunkte des gezeichneten Elements haben genau diese Farbe.
    int pixelsWith(QWidget& widget, const QColor& color) {
        const QImage image = widget.grab().toImage();
        int count = 0;
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                count += image.pixelColor(x, y).rgb() == color.rgb() ? 1 : 0;
            }
        }
        return count;
    }

    // Eine Fläche füllt mehr Bildpunkte als die Kante eines Buchstabens.
    constexpr int areaSize = 200;
}

class ThemeTest : public QObject {
    Q_OBJECT

private slots:
    void init() {
        library_ = std::make_unique<Library>();
        QVERIFY(library_->ready);
        window_ = std::make_unique<MainWindow>(library_->service, fixedTime);
        window_->show();
    }

    void cleanup() {
        window_.reset();
        library_.reset();
    }

    void isAlwaysLight() {
        // Ohne Bildschirm kennt Qt kein Farbschema, dann zählen nur die gezeichneten Farben.
        QVERIFY(QGuiApplication::styleHints()->colorScheme() != Qt::ColorScheme::Dark);
        QVERIFY(pixelsWith(*window_, "#E9ECF1") > areaSize);
        QVERIFY(pixelsWith(*window_, "#DDE2EA") > areaSize);
    }

    void buttonsHaveTheirColors() {
        window_->showView(View::Books);
        const auto& books = *window_->findChild<bib::app::BookView*>();
        clickRow(books, 0);
        QVERIFY(pixelsWith(buttonOf(books, "add"), "#1F6FB2") > areaSize);
        QVERIFY(pixelsWith(buttonOf(books, "edit"), "#FFFFFF") > areaSize);
        QCOMPARE(buttonOf(books, "delete").palette().color(QPalette::ButtonText), QColor("#B42318"));

        const auto& loans = *window_->findChild<bib::app::LoanView*>();
        window_->showView(View::Loans);
        QVERIFY(pixelsWith(buttonOf(loans, "lend"), "#1F6FB2") > areaSize);
        QVERIFY(pixelsWith(buttonOf(loans, "return"), "#1F6FB2") > areaSize);
    }

    void confirmationHasRedDeleteButton() {
        window_->showView(View::Books);
        const auto& books = *window_->findChild<bib::app::BookView*>();
        clickRow(books, 0);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            int redButtons = 0;
            for (QPushButton* button : dialog.findChildren<QPushButton*>()) {
                redButtons += pixelsWith(*button, "#B42318") > areaSize ? 1 : 0;
            }
            clickButton(dialog, "Abbrechen");
            QCOMPARE(redButtons, 1);
        });
        clickButtonOf(books, "delete");
        QVERIFY(robot.sawExactlyExpectedDialogs());
    }

    void fieldsShowArrows() {
        window_->showView(View::Books);
        QVERIFY(pixelsWith(*window_->findChild<bib::app::BookView*>()->findChild<QComboBox*>(), "#4A5466") > 0);
        window_->showView(View::Report);
        QVERIFY(pixelsWith(*window_->findChild<QDateEdit*>(), "#4A5466") > 0);
        bib::app::BookDialog dialog(library_->service, 2026);
        dialog.show();
        QVERIFY(pixelsWith(*dialog.findChild<QSpinBox*>(), "#4A5466") > 0);
    }

    void lockedSaveButtonIsGrey() {
        bib::app::BookDialog dialog(library_->service, 2026);
        dialog.show();
        QVERIFY(pixelsWith(buttonOf(dialog, "save"), "#C9D0DA") > areaSize);
    }

    void statusIsShownAsBadge() {
        window_->showView(View::Books);
        QWidget& table = tableOf(*window_->findChild<bib::app::BookView*>());
        QVERIFY(pixelsWith(table, "#E3F3E8") > areaSize);
        QVERIFY(pixelsWith(table, "#FDF1D8") > areaSize);
    }

    void transactionIsShownAsBadge() {
        QWidget& table = tableOf(*window_->findChild<bib::app::LoanView*>());
        QVERIFY(pixelsWith(table, "#FDF1D8") > areaSize);
        QVERIFY(pixelsWith(table, "#E6F0FA") > areaSize);
    }

    void selectedRowIsLightBlue() {
        window_->showView(View::Books);
        const auto& books = *window_->findChild<bib::app::BookView*>();
        QCOMPARE(pixelsWith(tableOf(books), "#E6F0FA"), 0);
        clickRow(books, 0);
        QVERIFY(pixelsWith(tableOf(books), "#E6F0FA") > areaSize);
    }

    void navigationShowsIconsAndSelection() {
        auto& navigation = *window_->findChild<QListWidget*>("navigation");
        for (int row = 0; row < navigation.count(); ++row) {
            QVERIFY(!navigation.item(row)->icon().isNull());
        }
        QVERIFY(pixelsWith(navigation, "#F7F8FA") > areaSize);
        QVERIFY(pixelsWith(navigation, "#DCE8F5") > areaSize);
    }

    void windowTitleNamesView() {
        QCOMPARE(window_->windowTitle(), "Bibliotheksverwaltung – Ausleihe & Rückgabe");
        window_->showView(View::Books);
        QCOMPARE(window_->windowTitle(), "Bibliotheksverwaltung – Bücher");
    }

private:
    std::unique_ptr<Library> library_;
    std::unique_ptr<MainWindow> window_;
};

int runThemeTest(const QStringList& arguments) {
    ThemeTest test;
    return QTest::qExec(&test, arguments);
}

#include "ThemeTest.moc"
