#include "bib/app/SortableTable.hpp"

#include <QHeaderView>
#include <QItemSelectionModel>
#include <QSortFilterProxyModel>

#include "bib/app/TableRoles.hpp"

namespace bib::app {
    namespace {
        // Qt versteht die Spalte -1 als "nicht sortiert".
        constexpr int noColumn = -1;
    }

    SortableTable::SortableTable(QAbstractItemModel& model, QWidget* parent)
        : QTableView(parent), proxy_(new QSortFilterProxyModel(this)) {
        proxy_->setSourceModel(&model);
        proxy_->setSortRole(sortRole);
        proxy_->setSortLocaleAware(true);
        setModel(proxy_);

        horizontalHeader()->setSortIndicator(noColumn, Qt::AscendingOrder);
        setSortingEnabled(true);

        setSelectionBehavior(SelectRows);
        setSelectionMode(SingleSelection);
        setEditTriggers(NoEditTriggers);
        verticalHeader()->hide();
    }

    std::optional<int> SortableTable::selectedRow() const {
        const QModelIndexList rows = selectionModel()->selectedRows();
        if (rows.isEmpty()) {
            return std::nullopt;
        }
        return proxy_->mapToSource(rows.first()).row();
    }
}
