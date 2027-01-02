#include <chrono>
#include <memory>

#include <QDateEdit>
#include <QDateTime>
#include <QGroupBox>
#include <QLabel>
#include <QObject>
#include <QtTest>

#include "MemoryStorage.hpp"
#include "TestRuns.hpp"
#include "ViewHelpers.hpp"
#include "bib/LibraryService.hpp"
#include "bib/app/ReportView.hpp"
#include "bib/app/TransactionTableModel.hpp"

using bib::app::ReportView;
using Column = bib::app::TransactionTableModel::Column;

namespace {
    const QDate yesterday(2026, 12, 20);
    const QDate today(2026, 12, 21);

    std::chrono::sys_seconds localTime(QDate date, QTime time) {
        return std::chrono::sys_seconds(std::chrono::seconds(QDateTime(date, time).toSecsSinceEpoch()));
    }

    // Gestern zwei Ausleihen und eine Rückgabe, heute eine Ausleihe.
    struct Library {
        Library() {
            storage.saveBooks({{1042, "9783150096765", "Der Process", "Franz Kafka", 1925},
                               {1048, "9783522202107", "Momo", "Michael Ende", 1973}},
                              1049);
            storage.saveMembers({{42, "Lena", "Hoffmann", "lena.h@example.de"}}, 43);
            ready = service.load().ok() && service.lendBook(42, 1042).ok();
            now = localTime(yesterday, QTime(11, 0));
            ready = ready && service.lendBook(42, 1048).ok();
            now = localTime(yesterday, QTime(12, 0));
            ready = ready && service.returnBook(1042).ok();
            now = localTime(today, QTime(9, 30));
            ready = ready && service.lendBook(42, 1042).ok();
        }

        std::chrono::sys_seconds now = localTime(yesterday, QTime(10, 0));
        bib::Clock clock = [this] { return now; };
        bib::MemoryStorage storage{clock};
        bib::LibraryService service{storage, clock};
        bool ready = false;
    };

    QDateEdit& dateField(const ReportView& view) {
        return *view.findChild<QDateEdit*>("date");
    }

    QString textOf(const ReportView& view, const QString& name) {
        return view.findChild<QLabel*>(name)->text();
    }
}

class ReportViewTest : public QObject {
    Q_OBJECT

private slots:
    void init() {
        library_ = std::make_unique<Library>();
        QVERIFY(library_->ready);
        view_ = std::make_unique<ReportView>(library_->service, library_->clock);
        view_->resize(1000, 700);
        view_->show();
    }

    void cleanup() {
        view_.reset();
        library_.reset();
    }

    void startsWithToday() {
        QCOMPARE(dateField(*view_).date(), today);
        QCOMPARE(textOf(*view_, "lendCount"), "1");
        QCOMPARE(textOf(*view_, "returnCount"), "0");
        QCOMPARE(shownColumn(*view_, static_cast<int>(Column::Book)), QStringList({"Der Process · B-01042"}));
    }

    void showsReportOfChosenDate() {
        dateField(*view_).setDate(yesterday);
        QCOMPARE(textOf(*view_, "lendCount"), "2");
        QCOMPARE(textOf(*view_, "returnCount"), "1");
        QCOMPARE(shownColumn(*view_, static_cast<int>(Column::Time)), QStringList({"12:00", "11:00", "10:00"}));
        QCOMPARE(view_->findChild<QGroupBox*>("transactions")->title(), "Vorgänge am 20.12.2026");
    }

    void showsDayWithoutTransactions() {
        dateField(*view_).setDate(QDate(2026, 11, 1));
        QCOMPARE(textOf(*view_, "lendCount"), "0");
        QCOMPARE(textOf(*view_, "returnCount"), "0");
        QCOMPARE(tableOf(*view_).model()->rowCount(), 0);
    }

    void offersCalendar() {
        QVERIFY(dateField(*view_).calendarPopup());
    }

    void tomorrowCannotBeChosen() {
        QDateEdit& field = dateField(*view_);
        field.setDate(today.addDays(1));
        QCOMPARE(field.date(), today);
        field.setFocus();
        QTest::keyClick(&field, Qt::Key_Up);
        QCOMPARE(field.date(), today);
    }

    // Das Programm läuft über Mitternacht weiter.
    void newDayCanBeChosenLater() {
        view_->hide();
        library_->now += std::chrono::days(1);
        view_->show();
        dateField(*view_).setDate(today.addDays(1));
        QCOMPARE(dateField(*view_).date(), today.addDays(1));
    }

    void showsNewTransactionsWhenOpenedAgain() {
        view_->hide();
        QVERIFY(library_->service.returnBook(1042).ok());
        view_->show();
        QCOMPARE(textOf(*view_, "returnCount"), "1");
    }

private:
    std::unique_ptr<Library> library_;
    std::unique_ptr<ReportView> view_;
};

int runReportViewTest(const QStringList& arguments) {
    ReportViewTest test;
    return QTest::qExec(&test, arguments);
}

#include "ReportViewTest.moc"
