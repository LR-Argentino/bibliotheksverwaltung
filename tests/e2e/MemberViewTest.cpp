#include <chrono>
#include <memory>

#include <QDateTime>
#include <QObject>
#include <QSignalSpy>
#include <QtTest>

#include "DialogRobot.hpp"
#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/MemberTableModel.hpp"
#include "bib/app/MemberView.hpp"

using bib::app::MemberView;
using Column = bib::app::MemberTableModel::Column;

namespace {
    // Zeitpunkt, an dem die Uhr dieses Rechners den 07.12.2026, 10:00 Uhr zeigt.
    std::chrono::sys_seconds fixedTime() {
        const QDateTime local(QDate(2026, 12, 7), QTime(10, 0));
        return std::chrono::sys_seconds(std::chrono::seconds(local.toSecsSinceEpoch()));
    }

    // Lena Hoffmann hat zwei Bücher ausgeliehen, die anderen keins.
    struct Library {
        Library() {
            storage.saveBooks({{1042, "9783150096765", "Der Process", "Franz Kafka", 1925},
                               {1046, "9783518366820", "Siddhartha", "Hermann Hesse", 1922},
                               {1048, "9783522202107", "Momo", "Michael Ende", 1973}},
                              1049);
            storage.saveMembers({{5, "Anna", "Becker", "a.becker@example.de"},
                                 {42, "Lena", "Hoffmann", "lena.h@example.de"},
                                 {76, "Mira", "Novak", "mira.novak@example.de"}},
                                77);
            ready = service.load().ok() && service.lendBook(42, 1042).ok() && service.lendBook(42, 1046).ok();
        }

        bib::MemoryStorage storage{fixedTime};
        bib::LibraryService service{storage, fixedTime};
        bool ready = false;
    };

    QStringList shownNames(const MemberView& view) {
        return shownColumn(view, static_cast<int>(Column::Name));
    }

    void fill(QDialog& dialog, const QString& name, const QString& text) {
        auto* field = dialog.findChild<QLineEdit*>(name);
        field->selectAll();
        QTest::keyClicks(field, text);
    }
}

class MemberViewTest : public QObject {
    Q_OBJECT

private slots:
    void init() {
        library_ = std::make_unique<Library>();
        QVERIFY(library_->ready);
        view_ = std::make_unique<MemberView>(library_->service);
        view_->resize(1000, 700);
        view_->show();
    }

    void cleanup() {
        view_.reset();
        library_.reset();
    }

    // --- Suche und Detailspalte ---

    void typingFiltersTable() {
        QCOMPARE(shownNames(*view_), QStringList({"Anna Becker", "Lena Hoffmann", "Mira Novak"}));
        QTest::keyClicks(&searchFieldOf(*view_), "hoff");
        QCOMPARE(shownNames(*view_), QStringList({"Lena Hoffmann"}));
        searchFieldOf(*view_).clear();
        QCOMPARE(shownNames(*view_).size(), 3);
    }

    void searchFieldStopsAt100Characters() {
        QTest::keyClicks(&searchFieldOf(*view_), QString(101, 'a'));
        QCOMPARE(searchFieldOf(*view_).text().size(), 100);
    }

    void showsMemberWithLentBooks() {
        clickRow(*view_, 1);
        const QStringList texts = detailTexts(*view_);
        for (const QString expected : {"Lena Hoffmann", "Lena", "Hoffmann", "A-0042", "lena.h@example.de",
                                       "Ausgeliehene Bücher (2)", "Der Process", "B-01042", "Siddhartha", "B-01046",
                                       "seit 07.12.2026"}) {
            QVERIFY2(texts.contains(expected), qPrintable(expected + " fehlt in: " + texts.join(" | ")));
        }
        QVERIFY(!texts.join(' ').contains("Momo"));
    }

    void showsMemberWithoutBooks() {
        clickRow(*view_, 0);
        const QStringList texts = detailTexts(*view_);
        QVERIFY(texts.contains("Anna Becker"));
        QVERIFY(texts.contains("Ausgeliehene Bücher (0)"));
        QVERIFY(!texts.join(' ').contains("seit"));
    }

    // --- Anlegen, bearbeiten, löschen ---

    void addsMember() {
        const QSignalSpy changes(view_.get(), &MemberView::dataChanged);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dialog.windowTitle(), "Neue Person");
            fill(dialog, "firstName", "Tom");
            fill(dialog, "lastName", "Yilmaz");
            fill(dialog, "email", "tom.yilmaz@example.de");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(*view_, "add");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownNames(*view_), QStringList({"Anna Becker", "Lena Hoffmann", "Mira Novak", "Tom Yilmaz"}));
        QVERIFY(detailTexts(*view_).contains("Tom Yilmaz"));
        QCOMPARE(changes.count(), 1);
    }

    void editsSelectedMember() {
        clickRow(*view_, 2);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dialog.windowTitle(), "Person bearbeiten – A-0076");
            fill(dialog, "lastName", "Lange");
            clickButton(dialog, "Speichern");
        });
        clickButtonOf(*view_, "edit");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownNames(*view_), QStringList({"Anna Becker", "Lena Hoffmann", "Mira Lange"}));
        QVERIFY(detailTexts(*view_).contains("Mira Lange"));
    }

    void deletesAfterConfirmation() {
        clickRow(*view_, 0);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            const auto& box = dynamic_cast<QMessageBox&>(dialog);
            QCOMPARE(box.text(), "Person wirklich löschen?");
            QCOMPARE(box.informativeText(), "Anna Becker (A-0005) wird dauerhaft aus daten/ausleihende.dat entfernt. "
                                            "Das lässt sich nicht rückgängig machen.");
            clickButton(dialog, "Löschen");
        });
        clickButtonOf(*view_, "delete");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownNames(*view_), QStringList({"Lena Hoffmann", "Mira Novak"}));
        QVERIFY(!library_->service.findMember(5).ok());
    }

    void keepsMemberWithoutConfirmation() {
        clickRow(*view_, 0);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) { clickButton(dialog, "Abbrechen"); });
        clickButtonOf(*view_, "delete");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QVERIFY(library_->service.findMember(5).ok());
    }

    void showsRuleViolationAsDialog() {
        clickRow(*view_, 1);
        DialogRobot robot;
        robot.expect([](QDialog& dialog) { clickButton(dialog, "Löschen"); });
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "Lena Hoffmann (A-0042) hat noch 2 ausgeliehene Bücher. Bitte zuerst die Rückgabe buchen.");
            clickButton(dialog, "OK");
        });
        clickButtonOf(*view_, "delete");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownNames(*view_).size(), 3);
    }

private:
    std::unique_ptr<Library> library_;
    std::unique_ptr<MemberView> view_;
};

int runMemberViewTest(const QStringList& arguments) {
    MemberViewTest test;
    return QTest::qExec(&test, arguments);
}

#include "MemberViewTest.moc"
