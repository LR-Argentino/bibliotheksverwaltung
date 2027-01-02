#include "bib/app/TransactionTable.hpp"

#include <algorithm>
#include <utility>

#include <QHeaderView>

#include "bib/app/TransactionTableModel.hpp"

namespace bib::app {
    namespace {
        constexpr int typeColumnWidth = 130;
    }

    TransactionTable::TransactionTable(QWidget* parent) : TransactionTable(new TransactionTableModel, parent) {}

    TransactionTable::TransactionTable(TransactionTableModel* model, QWidget* parent)
        : SortableTable(*model, parent), model_(model) {
        // Ab hier gehört das Modell der Tabelle und wird mit ihr gelöscht.
        model_->setParent(this);
        setObjectName("table");

        using Column = TransactionTableModel::Column;
        horizontalHeader()->resizeSection(static_cast<int>(Column::Type), typeColumnWidth);
        horizontalHeader()->setSectionResizeMode(static_cast<int>(Column::Book), QHeaderView::Stretch);
        horizontalHeader()->setSectionResizeMode(static_cast<int>(Column::Member), QHeaderView::Stretch);
    }

    void TransactionTable::showTransactions(std::vector<Transaction> transactions) {
        std::ranges::reverse(transactions);
        model_->setItems(std::move(transactions));
    }
}
