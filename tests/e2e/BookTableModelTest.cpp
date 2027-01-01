#include <string>
#include <vector>

#include <QAbstractItemModelTester>
#include <QObject>
#include <QSignalSpy>
#include <QtTest>

#include "TestRuns.hpp"
#include "bib/Book.hpp"
#include "bib/app/BookTableModel.hpp"
#include "bib/app/StringConversion.hpp"
#include "bib/app/TableRoles.hpp"

using bib::app::BookTableModel;
using Column = BookTableModel::Column;

namespace {
    std::vector<bib::Book> twoBooks() {
        std::vector<bib::Book> books{
            {1042, "9783150096765", "Der Process", "Franz Kafka", 1925},
            {1051, "9783522202275", "Krabat", "Otfried Preußler", 1971},
        };
        books.front().lendTo(42);
        return books;
    }

    QModelIndex cell(const BookTableModel& model, int row, Column column) {
        return model.index(row, static_cast<int>(column));
    }
}

class BookTableModelTest : public QObject {
    Q_OBJECT

private slots:
    void isEmptyAtFirst() {
        const BookTableModel model;
        QCOMPARE(model.rowCount(), 0);
        QCOMPARE(model.columnCount(), 6);
    }

    void showsColumnTitles() {
        const BookTableModel model;
        QStringList titles;
        for (int column = 0; column < model.columnCount(); ++column) {
            titles << model.headerData(column, Qt::Horizontal).toString();
        }
        QCOMPARE(titles, QStringList({"Buch-ID", "Titel", "Autor", "ISBN", "Jahr", "Status"}));
    }

    void setItemsReplacesRows() {
        BookTableModel model;
        const QSignalSpy reset(&model, &QAbstractItemModel::modelReset);

        model.setItems(twoBooks());
        QCOMPARE(model.rowCount(), 2);

        model.setItems({});
        QCOMPARE(model.rowCount(), 0);
        QCOMPARE(reset.count(), 2);
    }

    void itemAtReturnsBookOfRow() {
        BookTableModel model;
        model.setItems(twoBooks());
        QCOMPARE(model.itemAt(0).id(), 1042U);
        QCOMPARE(model.itemAt(1).id(), 1051U);
    }

    void showsBook() {
        BookTableModel model;
        model.setItems(twoBooks());
        QCOMPARE(cell(model, 0, Column::Id).data().toString(), "B-01042");
        QCOMPARE(cell(model, 0, Column::Title).data().toString(), "Der Process");
        QCOMPARE(cell(model, 0, Column::Isbn).data().toString(), "9783150096765");
        QCOMPARE(cell(model, 0, Column::Status).data().toString(), "Ausgeliehen");
        QCOMPARE(cell(model, 1, Column::Status).data().toString(), "Verfügbar");
    }

    // Als Zahl bekäme das Jahr in der Tabelle einen Tausenderpunkt: "1.925".
    void showsYearAsText() {
        BookTableModel model;
        model.setItems(twoBooks());
        const QVariant year = cell(model, 0, Column::Year).data();
        QCOMPARE(year.typeId(), static_cast<int>(QMetaType::QString));
        QCOMPARE(year.toString(), "1925");
    }

    void showsUmlauts() {
        BookTableModel model;
        model.setItems(twoBooks());
        const QString author = cell(model, 1, Column::Author).data().toString();
        QCOMPARE(author, "Otfried Preußler");
        QCOMPARE(author.size(), 16);
    }

    void convertsTextInBothDirections() {
        const std::string text = "Äpfel, Öl, Übermut, Straße, 📚";
        QCOMPARE(bib::app::toStdString(bib::app::toQString(text)), text);
        QCOMPARE(bib::app::toQString("ä").size(), 1);
    }

    void sortsIdAndYearAsNumbers() {
        BookTableModel model;
        model.setItems(twoBooks());
        QCOMPARE(cell(model, 0, Column::Id).data(bib::app::sortRole), QVariant(1042U));
        QCOMPARE(cell(model, 0, Column::Year).data(bib::app::sortRole), QVariant(1925));
        QCOMPARE(cell(model, 0, Column::Title).data(bib::app::sortRole), QVariant("Der Process"));
    }

    // Der Prüfer von Qt meldet Verstöße gegen die Regeln für Modelle als Testfehler.
    void followsModelRules() {
        BookTableModel model;
        const QAbstractItemModelTester tester(&model, QAbstractItemModelTester::FailureReportingMode::QtTest);
        model.setItems(twoBooks());
        model.setItems({});
    }
};

int runBookTableModelTest(const QStringList& arguments) {
    BookTableModelTest test;
    return QTest::qExec(&test, arguments);
}

#include "BookTableModelTest.moc"
