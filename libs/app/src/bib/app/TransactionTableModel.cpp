#include "bib/app/TransactionTableModel.hpp"

#include <array>
#include <cstddef>
#include <utility>

#include <QDateTime>
#include <QString>

#include "bib/IdFormat.hpp"
#include "bib/TransactionType.hpp"
#include "bib/app/Badge.hpp"
#include "bib/app/StringConversion.hpp"
#include "bib/app/TableRoles.hpp"

namespace bib::app {
    namespace {
        constexpr std::array columnTitles{"Uhrzeit", "Vorgang", "Buch", "Ausleihende"};

        qint64 secondsSinceEpoch(const Transaction& transaction) {
            return transaction.timestamp.time_since_epoch().count();
        }

        // QDateTime rechnet den gespeicherten UTC-Zeitpunkt in die Ortszeit um.
        QString timeText(const Transaction& transaction) {
            return QDateTime::fromSecsSinceEpoch(secondsSinceEpoch(transaction)).toString(QStringLiteral("HH:mm"));
        }

        QString typeText(TransactionType type) {
            return type == TransactionType::Lend ? QStringLiteral("Ausleihe") : QStringLiteral("Rückgabe");
        }

        QString displayText(const Transaction& transaction, TransactionTableModel::Column column) {
            switch (column) {
                case TransactionTableModel::Column::Time: return timeText(transaction);
                case TransactionTableModel::Column::Type: return typeText(transaction.type);
                case TransactionTableModel::Column::Book:
                    return toQString(transaction.bookTitle + " · " + formatBookId(transaction.bookId));
                case TransactionTableModel::Column::Member:
                    return toQString(transaction.memberName + " (" + formatMemberId(transaction.memberId) + ")");
            }
            return {};
        }

        QVariant sortValue(const Transaction& transaction, TransactionTableModel::Column column) {
            switch (column) {
                case TransactionTableModel::Column::Time: return secondsSinceEpoch(transaction);
                default: return displayText(transaction, column);
            }
        }
    }

    void TransactionTableModel::setItems(std::vector<Transaction> items) {
        beginResetModel();
        items_ = std::move(items);
        endResetModel();
    }

    const Transaction& TransactionTableModel::itemAt(int row) const {
        return items_.at(static_cast<std::size_t>(row));
    }

    int TransactionTableModel::rowCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(items_.size());
    }

    int TransactionTableModel::columnCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(columnTitles.size());
    }

    QVariant TransactionTableModel::data(const QModelIndex& index, int role) const {
        if (!checkIndex(index, CheckIndexOption::IndexIsValid)) {
            return {};
        }

        const Transaction& transaction = itemAt(index.row());
        const auto column = static_cast<Column>(index.column());
        switch (role) {
            case Qt::DisplayRole: return displayText(transaction, column);
            case sortRole: return sortValue(transaction, column);
            case badgeRole:
                return column == Column::Type ? QVariant::fromValue(badgeFor(transaction.type)) : QVariant();
            default: return {};
        }
    }

    QVariant TransactionTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
        if (role != Qt::DisplayRole || orientation != Qt::Horizontal || section < 0 || section >= columnCount()) {
            return {};
        }
        return toQString(columnTitles.at(static_cast<std::size_t>(section)));
    }
}
