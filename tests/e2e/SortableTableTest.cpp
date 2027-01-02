#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <QHeaderView>
#include <QObject>
#include <QtTest>

#include "TestRuns.hpp"
#include "bib/Book.hpp"
#include "bib/app/BookTableModel.hpp"
#include "bib/app/SortableTable.hpp"

using bib::app::BookTableModel;
using bib::app::SortableTable;
using Column = BookTableModel::Column;

namespace {
    bib::Book book(std::uint32_t id, std::string title) {
        return {id, "9783150096765", std::move(title), "Franz Kafka", 1925};
    }

    // Klickt wie ein Mensch auf den Spaltenkopf.
    void clickHeader(const SortableTable& table, Column column) {
        const QHeaderView* header = table.horizontalHeader();
        const int section = static_cast<int>(column);
        const QPoint center(header->sectionViewportPosition(section) + header->sectionSize(section) / 2,
                            header->height() / 2);
        QTest::mouseClick(header->viewport(), Qt::LeftButton, Qt::NoModifier, center);
    }

    QStringList shownTexts(const SortableTable& table, Column column) {
        QStringList texts;
        for (int row = 0; row < table.model()->rowCount(); ++row) {
            texts << table.model()->index(row, static_cast<int>(column)).data().toString();
        }
        return texts;
    }
}

class SortableTableTest : public QObject {
    Q_OBJECT

private slots:
    void keepsOrderOfModelAtFirst() {
        BookTableModel model;
        const SortableTable table(model);
        // Weder nach ID noch nach Titel sortiert, damit jede Sortierung auffällt.
        model.setItems({book(2, "Momo"), book(3, "Krabat"), book(1, "Siddhartha")});
        QCOMPARE(shownTexts(table, Column::Title), QStringList({"Momo", "Krabat", "Siddhartha"}));
    }

    void sortsByClickedColumn() {
        BookTableModel model;
        SortableTable table(model);
        model.setItems({book(1, "Momo"), book(2, "Krabat"), book(3, "Siddhartha")});
        table.show();

        clickHeader(table, Column::Title);
        QCOMPARE(shownTexts(table, Column::Title), QStringList({"Krabat", "Momo", "Siddhartha"}));

        clickHeader(table, Column::Title);
        QCOMPARE(shownTexts(table, Column::Title), QStringList({"Siddhartha", "Momo", "Krabat"}));
    }

    void sortsUmlautsLikeBaseLetters() {
        BookTableModel model;
        SortableTable table(model);
        model.setItems({book(1, "Zauberberg"), book(2, "Ödipus"), book(3, "Momo"), book(4, "Pippi")});
        table.show();

        clickHeader(table, Column::Title);
        QCOMPARE(shownTexts(table, Column::Title), QStringList({"Momo", "Ödipus", "Pippi", "Zauberberg"}));
    }

    // Als Text stünde "B-100000" vor "B-99999".
    void sortsIdsByNumber() {
        BookTableModel model;
        SortableTable table(model);
        model.setItems({book(100000, "Momo"), book(99999, "Krabat")});
        table.show();

        clickHeader(table, Column::Id);
        QCOMPARE(shownTexts(table, Column::Id), QStringList({"B-99999", "B-100000"}));
    }

    void staysSortedAfterSetItems() {
        BookTableModel model;
        SortableTable table(model);
        table.show();
        clickHeader(table, Column::Title);

        model.setItems({book(1, "Momo"), book(2, "Krabat")});
        QCOMPARE(shownTexts(table, Column::Title), QStringList({"Krabat", "Momo"}));
    }

    void selectionReturnsShownRecord() {
        BookTableModel model;
        SortableTable table(model);
        model.setItems({book(1, "Momo"), book(2, "Krabat")});
        table.show();
        clickHeader(table, Column::Title);

        // Angezeigt steht "Krabat" in Zeile 0, im Modell in Zeile 1.
        const QModelIndex shown = table.model()->index(0, static_cast<int>(Column::Title));
        QTest::mouseClick(table.viewport(), Qt::LeftButton, Qt::NoModifier, table.visualRect(shown).center());

        QCOMPARE(table.selectedRow(), std::optional<int>(1));
        QCOMPARE(model.itemAt(*table.selectedRow()).title(), std::string("Krabat"));
    }

    void selectsRowOfModel() {
        BookTableModel model;
        SortableTable table(model);
        model.setItems({book(1, "Momo"), book(2, "Krabat")});
        table.sortByColumn(static_cast<int>(Column::Title), Qt::AscendingOrder);

        table.selectModelRow(1);
        QCOMPARE(table.selectedRow(), std::optional<int>(1));
        QCOMPARE(table.selectionModel()->selectedRows().constFirst().row(), 0);
    }

    void hasNoSelectedRowAtFirst() {
        BookTableModel model;
        const SortableTable table(model);
        model.setItems({book(1, "Momo")});
        QCOMPARE(table.selectedRow(), std::optional<int>());
    }

    void selectsWholeRowsAndIsReadOnly() {
        BookTableModel model;
        const SortableTable table(model);
        QCOMPARE(table.selectionBehavior(), QAbstractItemView::SelectRows);
        QCOMPARE(table.selectionMode(), QAbstractItemView::SingleSelection);
        QCOMPARE(table.editTriggers(), QAbstractItemView::NoEditTriggers);
    }
};

int runSortableTableTest(const QStringList& arguments) {
    SortableTableTest test;
    return QTest::qExec(&test, arguments);
}

#include "SortableTableTest.moc"
