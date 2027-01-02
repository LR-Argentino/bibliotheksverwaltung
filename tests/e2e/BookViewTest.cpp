#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <QComboBox>
#include <QDateTime>
#include <QObject>
#include <QSignalSpy>
#include <QSpinBox>
#include <QtTest>

#include "DialogRobot.hpp"
#include "FailingStorage.hpp"
#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/Book.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Member.hpp"
#include "bib/app/BookTableModel.hpp"
#include "bib/app/BookView.hpp"

using bib::app::BookView;
using Column = bib::app::BookTableModel::Column;

namespace {
    // Zeitpunkt, an dem die Uhr dieses Rechners den 07.12.2026, 10:00 Uhr zeigt.
    std::chrono::sys_seconds fixedTime() {
        const QDateTime local(QDate(2026, 12, 7), QTime(10, 0));
        return std::chrono::sys_seconds(std::chrono::seconds(local.toSecsSinceEpoch()));
    }

    // "Der Process" ist an Lena Hoffmann ausgeliehen, die anderen Bücher sind verfügbar.
    struct Library {
        Library() {
            storage.saveBooks({{1042, "9783150096765", "Der Process", "Franz Kafka", 1925},
                               {1043, "9783150093900", "Das Schloss", "Franz Kafka", 1926},
                               {1048, "9783522202107", "Momo", "Michael Ende", 1973}},
                              1049);
            storage.saveMembers({{42, "Lena", "Hoffmann", "lena.h@example.de"}}, 43);
            ready = service.load().ok() && service.lendBook(42, 1042).ok();
        }

        bib::MemoryStorage storage{fixedTime};
        bib::LibraryService service{storage, fixedTime};
        bool ready = false;
    };

    QStringList shownTitles(const BookView& view) {
        return shownColumn(view, static_cast<int>(Column::Title));
    }

    void chooseStatus(const BookView& view, const QString& text) {
        view.findChild<QComboBox*>("statusFilter")->setCurrentText(text);
    }

    void fill(QDialog& dialog, const QString& name, const QString& text) {
        auto* field = dialog.findChild<QLineEdit*>(name);
        field->selectAll();
        QTest::keyClicks(field, text);
    }
}

class BookViewTest : public QObject {
    Q_OBJECT

private slots:
    void init() {
        library_ = std::make_unique<Library>();
        QVERIFY(library_->ready);
        view_ = std::make_unique<BookView>(library_->service, fixedTime);
        view_->resize(1000, 700);
        view_->show();
    }

    void cleanup() {
        view_.reset();
        library_.reset();
    }

    // --- Suchen und filtern ---

    void showsAllBooksAtFirst() {
        QCOMPARE(shownTitles(*view_), QStringList({"Der Process", "Das Schloss", "Momo"}));
    }

    void typingFiltersTable() {
        QTest::keyClicks(&searchFieldOf(*view_), "kafka");
        QCOMPARE(shownTitles(*view_), QStringList({"Der Process", "Das Schloss"}));

        searchFieldOf(*view_).clear();
        QCOMPARE(shownTitles(*view_), QStringList({"Der Process", "Das Schloss", "Momo"}));
    }

    void statusFiltersTable() {
        chooseStatus(*view_, "Ausgeliehen");
        QCOMPARE(shownTitles(*view_), QStringList({"Der Process"}));
        chooseStatus(*view_, "Verfügbar");
        QCOMPARE(shownTitles(*view_), QStringList({"Das Schloss", "Momo"}));
        chooseStatus(*view_, "Alle");
        QCOMPARE(shownTitles(*view_).size(), 3);
    }

    void searchAndStatusApplyTogether() {
        QTest::keyClicks(&searchFieldOf(*view_), "kafka");
        chooseStatus(*view_, "Verfügbar");
        QCOMPARE(shownTitles(*view_), QStringList({"Das Schloss"}));
    }

    void searchFieldStopsAt100Characters() {
        QTest::keyClicks(&searchFieldOf(*view_), QString(101, 'a'));
        QCOMPARE(searchFieldOf(*view_).text().size(), 100);
    }

    // --- Detailspalte ---

    void showsBorrowerAndLendDate() {
        clickRow(*view_, 0);
        const QStringList texts = detailTexts(*view_);
        for (const QString expected : {"Der Process", "Franz Kafka", "B-01042", "1925", "9783150096765", "Ausgeliehen",
                                       "Ausgeliehen an Lena Hoffmann (A-0042)\nseit 07.12.2026"}) {
            QVERIFY2(texts.contains(expected), qPrintable(expected + " fehlt in: " + texts.join(" | ")));
        }
    }

    void showsNoBorrowerForAvailableBook() {
        clickRow(*view_, 1);
        const QStringList texts = detailTexts(*view_);
        QVERIFY(texts.contains("Das Schloss"));
        QVERIFY(texts.contains("Verfügbar"));
        QVERIFY(!texts.join(' ').contains("Ausgeliehen"));
    }

    void showsDetailsOfSortedRow() {
        tableOf(*view_).sortByColumn(static_cast<int>(Column::Title), Qt::DescendingOrder);
        clickRow(*view_, 0);
        QVERIFY(detailTexts(*view_).contains("Momo"));
    }

    void keepsSelectionWhileBookIsFound() {
        clickRow(*view_, 1);
        QTest::keyClicks(&searchFieldOf(*view_), "schloss");
        QVERIFY(detailTexts(*view_).contains("Das Schloss"));
        QVERIFY(buttonOf(*view_, "edit").isEnabled());

        QTest::keyClicks(&searchFieldOf(*view_), "xyz");
        QVERIFY(!detailTexts(*view_).contains("Das Schloss"));
        QVERIFY(!buttonOf(*view_, "edit").isEnabled());
    }

    void showsHtmlInTitleAsPlainText() {
        QVERIFY(library_->service.updateBook(1048, {"9783522202107", "<b>Momo</b>", "Michael Ende", "1973"}).ok());
        view_->refresh();
        clickRow(*view_, 2);
        for (const QLabel* label : view_->findChild<QWidget*>("details")->findChildren<QLabel*>()) {
            QCOMPARE(label->textFormat(), Qt::PlainText);
        }

        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            for (const QLabel* label : dialog.findChildren<QLabel*>()) {
                if (label->text().contains("Momo")) {
                    QCOMPARE(label->textFormat(), Qt::PlainText);
                }
            }
            clickButton(dialog, "Abbrechen");
        });
        clickButtonOf(*view_, "delete");
        QVERIFY(robot.sawExactlyExpectedDialogs());
    }

    // --- Anlegen, bearbeiten, löschen ---

    void editAndDeleteNeedSelection() {
        QVERIFY(buttonOf(*view_, "add").isEnabled());
        QVERIFY(!buttonOf(*view_, "edit").isEnabled());
        QVERIFY(!buttonOf(*view_, "delete").isEnabled());
        clickRow(*view_, 0);
        QVERIFY(buttonOf(*view_, "edit").isEnabled());
        QVERIFY(buttonOf(*view_, "delete").isEnabled());
    }

    void addsBook() {
        const QSignalSpy changes(view_.get(), &BookView::dataChanged);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dialog.windowTitle(), "Neues Buch");
            QCOMPARE(dialog.findChild<QSpinBox*>("year")->maximum(), 2026);
            fill(dialog, "title", "Krabat");
            fill(dialog, "author", "Otfried");
            fill(dialog, "isbn", "978-3-522-20227-5");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(*view_, "add");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownTitles(*view_), QStringList({"Der Process", "Das Schloss", "Momo", "Krabat"}));
        QVERIFY(detailTexts(*view_).contains("Krabat"));
        QCOMPARE(changes.count(), 1);
    }

    void cancelledDialogAddsNothing() {
        const QSignalSpy changes(view_.get(), &BookView::dataChanged);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) { clickButton(dialog, "Abbrechen"); });
        clickButtonOf(*view_, "add");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownTitles(*view_).size(), 3);
        QCOMPARE(changes.count(), 0);
    }

    void editsSelectedBook() {
        clickRow(*view_, 2);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dialog.windowTitle(), "Buch bearbeiten – B-01048");
            fill(dialog, "title", "Jim Knopf");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(*view_, "edit");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownTitles(*view_), QStringList({"Der Process", "Das Schloss", "Jim Knopf"}));
        QVERIFY(detailTexts(*view_).contains("Jim Knopf"));
    }

    void deletesAfterConfirmation() {
        clickRow(*view_, 1);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            const auto& box = dynamic_cast<QMessageBox&>(dialog);
            QCOMPARE(box.text(), "Buch wirklich löschen?");
            QCOMPARE(box.informativeText(), "‚Das Schloss‘ (B-01043) wird dauerhaft aus daten/buecher.dat entfernt. "
                                            "Das lässt sich nicht rückgängig machen.");
            // Die Eingabetaste darf nichts löschen.
            QCOMPARE(box.defaultButton()->text(), "Abbrechen");
            clickButton(dialog, "Löschen");
        });
        clickButtonOf(*view_, "delete");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownTitles(*view_), QStringList({"Der Process", "Momo"}));
        QVERIFY(!library_->service.findBook(1043).ok());
        QVERIFY(!buttonOf(*view_, "delete").isEnabled());
    }

    void keepsBookWithoutConfirmation() {
        clickRow(*view_, 1);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) { clickButton(dialog, "Abbrechen"); });
        clickButtonOf(*view_, "delete");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownTitles(*view_).size(), 3);
        QVERIFY(library_->service.findBook(1043).ok());
    }

    void showsRuleViolationAsDialog() {
        clickRow(*view_, 0);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) { clickButton(dialog, "Löschen"); });
        robot.expect([](QDialog& dialog) {
            QVERIFY(dialog.isModal());
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "‚Der Process‘ ist ausgeliehen und kann erst nach der Rückgabe gelöscht werden.");
            clickButton(dialog, "OK");
        });
        clickButtonOf(*view_, "delete");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownTitles(*view_).size(), 3);
    }

    // Scheitert das Speichern, darf die Eingabe nicht verloren gehen.
    void reopensDialogWithInputAfterStorageError() {
        bib::FailingStorage storage;
        bib::LibraryService service(storage, fixedTime);
        BookView view(service, fixedTime);
        view.show();

        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            fill(dialog, "title", "Krabat");
            fill(dialog, "author", "Otfried");
            fill(dialog, "isbn", "9783522202275");
            clickButton(dialog, "Speichern");
        });
        robot.expect([](QDialog& dialog) {
            QVERIFY(dynamic_cast<QMessageBox&>(dialog).text().contains("buecher.dat"));
            clickButton(dialog, "OK");
        });
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dialog.findChild<QLineEdit*>("title")->text(), "Krabat");
            clickButton(dialog, "Abbrechen");
        });
        clickButtonOf(view, "add");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownTitles(view), QStringList());
    }

private:
    std::unique_ptr<Library> library_;
    std::unique_ptr<BookView> view_;
};

int runBookViewTest(const QStringList& arguments) {
    BookViewTest test;
    return QTest::qExec(&test, arguments);
}

#include "BookViewTest.moc"
