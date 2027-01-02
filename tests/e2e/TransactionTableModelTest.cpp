#include <chrono>
#include <vector>

#include <QAbstractItemModelTester>
#include <QDateTime>
#include <QObject>
#include <QSignalSpy>
#include <QtTest>

#include "TestRuns.hpp"
#include "bib/Transaction.hpp"
#include "bib/app/TableRoles.hpp"
#include "bib/app/TransactionTableModel.hpp"

using bib::app::TransactionTableModel;
using Column = TransactionTableModel::Column;

namespace {
    // Zeitpunkt, an dem die Uhr dieses Rechners am 21.12.2026 die angegebene Zeit zeigt.
    std::chrono::sys_seconds localTime(int hour, int minute) {
        const QDateTime local(QDate(2026, 12, 21), QTime(hour, minute));
        return std::chrono::sys_seconds(std::chrono::seconds(local.toSecsSinceEpoch()));
    }

    std::vector<bib::Transaction> lendAndReturn() {
        return {
            {
                .id = 1,
                .type = bib::TransactionType::Lend,
                .bookId = 1045,
                .memberId = 42,
                .timestamp = localTime(9, 5),
                .bookTitle = "Der Steppenwolf",
                .memberName = "Lena Hoffmann",
            },
            {
                .id = 2,
                .type = bib::TransactionType::Return,
                .bookId = 1048,
                .memberId = 108,
                .timestamp = localTime(14, 28),
                .bookTitle = "Momo",
                .memberName = "Jana Krüger",
            },
        };
    }

    QModelIndex cell(const TransactionTableModel& model, int row, Column column) {
        return model.index(row, static_cast<int>(column));
    }
}

class TransactionTableModelTest : public QObject {
    Q_OBJECT

private slots:
    void showsColumnTitles() {
        const TransactionTableModel model;
        QStringList titles;
        for (int column = 0; column < model.columnCount(); ++column) {
            titles << model.headerData(column, Qt::Horizontal).toString();
        }
        QCOMPARE(titles, QStringList({"Uhrzeit", "Vorgang", "Buch", "Ausleihende"}));
    }

    void setItemsReplacesRows() {
        TransactionTableModel model;
        const QSignalSpy reset(&model, &QAbstractItemModel::modelReset);

        model.setItems(lendAndReturn());
        QCOMPARE(model.rowCount(), 2);

        model.setItems({});
        QCOMPARE(model.rowCount(), 0);
        QCOMPARE(reset.count(), 2);
    }

    void itemAtReturnsTransactionOfRow() {
        TransactionTableModel model;
        model.setItems(lendAndReturn());
        QCOMPARE(model.itemAt(0).id, 1U);
        QCOMPARE(model.itemAt(1).id, 2U);
    }

    void showsTransaction() {
        TransactionTableModel model;
        model.setItems(lendAndReturn());
        QCOMPARE(cell(model, 0, Column::Time).data().toString(), "09:05");
        QCOMPARE(cell(model, 0, Column::Type).data().toString(), "Ausleihe");
        QCOMPARE(cell(model, 0, Column::Book).data().toString(), "Der Steppenwolf · B-01045");
        QCOMPARE(cell(model, 0, Column::Member).data().toString(), "Lena Hoffmann (A-0042)");
        QCOMPARE(cell(model, 1, Column::Type).data().toString(), "Rückgabe");
        QCOMPARE(cell(model, 1, Column::Member).data().toString(), "Jana Krüger (A-0108)");
    }

    // Die Anzeige endet bei den Minuten, sortiert wird auf die Sekunde genau.
    void sortsTimeBySeconds() {
        TransactionTableModel model;
        model.setItems(lendAndReturn());
        const qlonglong seconds = localTime(9, 5).time_since_epoch().count();
        QCOMPARE(cell(model, 0, Column::Time).data(bib::app::sortRole), QVariant(seconds));
    }

    void followsModelRules() {
        TransactionTableModel model;
        const QAbstractItemModelTester tester(&model, QAbstractItemModelTester::FailureReportingMode::QtTest);
        model.setItems(lendAndReturn());
        model.setItems({});
    }
};

int runTransactionTableModelTest(const QStringList& arguments) {
    TransactionTableModelTest test;
    return QTest::qExec(&test, arguments);
}

#include "TransactionTableModelTest.moc"
