#include <chrono>
#include <memory>

#include <QDateTime>
#include <QLabel>
#include <QLineEdit>
#include <QObject>
#include <QSignalSpy>
#include <QtTest>

#include "DialogRobot.hpp"
#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/LoanView.hpp"
#include "bib/app/TransactionTableModel.hpp"

using bib::app::LoanView;
using Column = bib::app::TransactionTableModel::Column;

namespace {
    std::chrono::sys_seconds localTime(QDate date, QTime time) {
        return std::chrono::sys_seconds(std::chrono::seconds(QDateTime(date, time).toSecsSinceEpoch()));
    }

    // "Der Process" ist seit dem 06.12. an Lena Hoffmann ausgeliehen, heute ist der 07.12.2026.
    struct Library {
        Library() {
            storage.saveBooks({{1042, "9783150096765", "Der Process", "Franz Kafka", 1925},
                               {1048, "9783522202107", "Momo", "Michael Ende", 1973}},
                              1049);
            storage.saveMembers({{17, "Tom", "Yilmaz", "tom.yilmaz@example.de"},
                                 {42, "Lena", "Hoffmann", "lena.h@example.de"}},
                                43);
            ready = service.load().ok() && service.lendBook(42, 1042).ok();
            now = localTime(QDate(2026, 12, 7), QTime(10, 0));
        }

        std::chrono::sys_seconds now = localTime(QDate(2026, 12, 6), QTime(9, 0));
        bib::Clock clock = [this] { return now; };
        bib::MemoryStorage storage{clock};
        bib::LibraryService service{storage, clock};
        bool ready = false;
    };

    QLineEdit& fieldOf(const LoanView& view, const QString& name) {
        return *view.findChild<QLineEdit*>(name);
    }

    // Leer, solange das Feld nicht als fehlerhaft markiert ist.
    QString shownError(const LoanView& view, const QString& name) {
        const auto* label = view.findChild<QLabel*>(name + "Error");
        return label->isHidden() ? QString() : label->text();
    }

    // Alle Texte der Kontrollanzeige unter einem Feld. Leer, solange sie nicht zu sehen ist.
    QStringList previewTexts(const LoanView& view, const QString& name) {
        const auto* preview = view.findChild<QWidget*>(name + "Preview");
        QStringList texts;
        if (!preview->isHidden()) {
            for (const QLabel* label : preview->findChildren<QLabel*>()) {
                texts << label->text();
            }
        }
        return texts;
    }

    QStringList shownBooks(const LoanView& view) {
        return shownColumn(view, static_cast<int>(Column::Book));
    }
}

class LoanViewTest : public QObject {
    Q_OBJECT

private slots:
    void init() {
        library_ = std::make_unique<Library>();
        QVERIFY(library_->ready);
        view_ = std::make_unique<LoanView>(library_->service, library_->clock);
        view_->resize(1000, 700);
        view_->show();
    }

    void cleanup() {
        view_.reset();
        library_.reset();
    }

    // --- 7.1 ID-Felder ---

    void idFieldsAcceptOnlyPrefixAndDigits_data() {
        QTest::addColumn<QString>("typed");
        QTest::addColumn<QString>("accepted");
        QTest::newRow("mit Präfix") << "B-01042" << "B-01042";
        QTest::newRow("ohne Präfix") << "1042" << "1042";
        QTest::newRow("kleines Präfix") << "b-1042" << "b-1042";
        QTest::newRow("andere Zeichen") << "xB-1 0_4x2" << "B-1042";
        QTest::newRow("Präfix nach Ziffern") << "10B-42" << "1042";
        QTest::newRow("Bindestrich allein") << "-42" << "42";
    }

    void idFieldsAcceptOnlyPrefixAndDigits() {
        QFETCH(QString, typed);
        QFETCH(QString, accepted);
        for (const QString name : {"returnBookId", "lendBookId", "lendMemberId"}) {
            QTest::keyClicks(&fieldOf(*view_, name), typed);
            QCOMPARE(fieldOf(*view_, name).text(), accepted);
        }
    }

    void reportsMemberIdInBookFieldAtOnce() {
        for (const QString name : {"lendBookId", "returnBookId"}) {
            QTest::keyClicks(&fieldOf(*view_, name), "A-");
            QCOMPARE(shownError(*view_, name),
                     "‚A-‘ ist eine Ausweis-Nr. Bitte geben Sie eine Buch-ID ein (B-…).");
            QTest::keyClicks(&fieldOf(*view_, name), "0042");
            QCOMPARE(shownError(*view_, name),
                     "‚A-0042‘ ist eine Ausweis-Nr. Bitte geben Sie eine Buch-ID ein (B-…).");
            QVERIFY(fieldOf(*view_, name).property("invalid").toBool());
        }
    }

    void reportsBookIdInMemberFieldAtOnce() {
        QTest::keyClicks(&fieldOf(*view_, "lendMemberId"), "B-01042");
        QCOMPARE(shownError(*view_, "lendMemberId"),
                 "‚B-01042‘ ist eine Buch-ID. Bitte geben Sie eine Ausweis-Nr. ein (A-…).");
    }

    void errorDisappearsAfterCorrection() {
        QLineEdit& field = fieldOf(*view_, "lendBookId");
        QTest::keyClicks(&field, "A-1042");
        field.selectAll();
        QTest::keyClicks(&field, "B-1042");
        QCOMPARE(shownError(*view_, "lendBookId"), "");
        QVERIFY(!field.property("invalid").toBool());
    }

    // Eine halb getippte ID ist noch kein Fehler.
    void staysQuietWhileTyping() {
        for (const QChar key : QString("B-01042")) {
            QTest::keyClicks(&fieldOf(*view_, "lendBookId"), key);
            QCOMPARE(shownError(*view_, "lendBookId"), "");
        }
    }

    // --- 7.3 Kontrollanzeige ---

    void showsMemberAndBookBeforeLending() {
        QVERIFY(previewTexts(*view_, "lendMemberId").isEmpty());
        QVERIFY(previewTexts(*view_, "lendBookId").isEmpty());

        QTest::keyClicks(&fieldOf(*view_, "lendMemberId"), "A-0042");
        QTest::keyClicks(&fieldOf(*view_, "lendBookId"), "B-01048");

        QVERIFY(previewTexts(*view_, "lendMemberId").contains("Lena Hoffmann"));
        QVERIFY(previewTexts(*view_, "lendBookId").contains("Momo"));
        QVERIFY(previewTexts(*view_, "lendBookId").contains("Verfügbar"));
        QVERIFY(library_->service.findBook(1048).value()->isAvailable());
    }

    void showsBorrowerBeforeReturn() {
        QTest::keyClicks(&fieldOf(*view_, "returnBookId"), "1042");
        const QStringList texts = previewTexts(*view_, "returnBookId");
        QVERIFY(texts.contains("Der Process"));
        QVERIFY(texts.contains("Ausgeliehen an Lena Hoffmann (A-0042)\nseit 06.12.2026"));
    }

    void hidesPreviewOfUnknownOrWrongId() {
        QLineEdit& field = fieldOf(*view_, "lendBookId");
        for (const QString text : {"B-09999", "A-0042", ""}) {
            field.setText("B-01048");
            QVERIFY(!previewTexts(*view_, "lendBookId").isEmpty());
            field.setText(text);
            QVERIFY(previewTexts(*view_, "lendBookId").isEmpty());
        }
    }

    void previewShowsChangesFromOtherViews() {
        QTest::keyClicks(&fieldOf(*view_, "lendBookId"), "B-01048");
        view_->hide();
        QVERIFY(library_->service.lendBook(17, 1048).ok());
        view_->show();
        QVERIFY(previewTexts(*view_, "lendBookId").contains("Ausgeliehen an Tom Yilmaz (A-0017)\nseit 07.12.2026"));
    }

    // --- 7.5 Buchen und Tagesliste ---

    void lendsBook() {
        const QSignalSpy changes(view_.get(), &LoanView::dataChanged);
        QVERIFY(shownBooks(*view_).isEmpty());
        QTest::keyClicks(&fieldOf(*view_, "lendMemberId"), "A-0017");
        QTest::keyClicks(&fieldOf(*view_, "lendBookId"), "B-01048");
        DialogRobot robot;
        clickButtonOf(*view_, "lend");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(library_->service.findBook(1048).value()->borrowerId(), 17U);
        QCOMPARE(shownBooks(*view_), QStringList({"Momo · B-01048"}));
        QCOMPARE(shownColumn(*view_, static_cast<int>(Column::Type)), QStringList({"Ausleihe"}));
        QCOMPARE(changes.count(), 1);
        // Bereit für den nächsten Vorgang.
        QCOMPARE(fieldOf(*view_, "lendMemberId").text(), "");
        QCOMPARE(fieldOf(*view_, "lendBookId").text(), "");
    }

    void returnsBook() {
        const QSignalSpy changes(view_.get(), &LoanView::dataChanged);
        QTest::keyClicks(&fieldOf(*view_, "returnBookId"), "B-01042");
        DialogRobot robot;
        clickButtonOf(*view_, "return");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QVERIFY(library_->service.findBook(1042).value()->isAvailable());
        QCOMPARE(shownColumn(*view_, static_cast<int>(Column::Type)), QStringList({"Rückgabe"}));
        QCOMPARE(changes.count(), 1);
        QCOMPARE(fieldOf(*view_, "returnBookId").text(), "");
    }

    void showsNewestTransactionFirst() {
        QVERIFY(library_->service.lendBook(17, 1048).ok());
        library_->now += std::chrono::minutes(5);
        QTest::keyClicks(&fieldOf(*view_, "returnBookId"), "1042");
        clickButtonOf(*view_, "return");
        QCOMPARE(shownBooks(*view_), QStringList({"Der Process · B-01042", "Momo · B-01048"}));
    }

    void showsRuleViolationAndKeepsInput() {
        const QSignalSpy changes(view_.get(), &LoanView::dataChanged);
        QTest::keyClicks(&fieldOf(*view_, "returnBookId"), "B-01048");
        const QString expected =
            QString::fromStdString(library_->service.returnBook(1048).message());
        DialogRobot robot;
        robot.expect([&expected](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(), expected);
            clickButton(dialog, "OK");
        });
        clickButtonOf(*view_, "return");

        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(fieldOf(*view_, "returnBookId").text(), "B-01048");
        QCOMPARE(changes.count(), 0);
    }

    void reportsUnknownBookAsDialog() {
        QTest::keyClicks(&fieldOf(*view_, "lendMemberId"), "A-0017");
        QTest::keyClicks(&fieldOf(*view_, "lendBookId"), "B-09999");
        DialogRobot robot;
        robot.expect([](QDialog& dialog) {
            QCOMPARE(dynamic_cast<QMessageBox&>(dialog).text(),
                     "Zur Buch-ID ‚B-09999‘ existiert kein Buch. Bitte die Eingabe prüfen.");
            clickButton(dialog, "OK");
        });
        clickButtonOf(*view_, "lend");
        QVERIFY(robot.sawExactlyExpectedDialogs());
    }

    void marksMissingAndIncompleteIdsWhenBooking() {
        QTest::keyClicks(&fieldOf(*view_, "lendBookId"), "B-0");
        DialogRobot robot;
        clickButtonOf(*view_, "lend");
        QVERIFY(robot.sawExactlyExpectedDialogs());
        QCOMPARE(shownError(*view_, "lendMemberId"), "Bitte geben Sie eine Ausweis-Nr. ein (A-…).");
        QCOMPARE(shownError(*view_, "lendBookId"),
                 "‚B-0‘ ist keine gültige Buch-ID. Bitte prüfen Sie die Eingabe, z. B. B-01042.");
        QVERIFY(shownBooks(*view_).isEmpty());
    }

    void listStartsEmptyOnNextDay() {
        QTest::keyClicks(&fieldOf(*view_, "returnBookId"), "1042");
        clickButtonOf(*view_, "return");
        QCOMPARE(shownBooks(*view_).size(), 1);

        view_->hide();
        library_->now += std::chrono::days(1);
        view_->show();
        QVERIFY(shownBooks(*view_).isEmpty());
    }

private:
    std::unique_ptr<Library> library_;
    std::unique_ptr<LoanView> view_;
};

int runLoanViewTest(const QStringList& arguments) {
    LoanViewTest test;
    return QTest::qExec(&test, arguments);
}

#include "LoanViewTest.moc"
