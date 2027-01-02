#include "bib/app/BookTableModel.hpp"

#include <array>
#include <cstddef>
#include <utility>

#include <QColor>
#include <QFont>
#include <QString>

#include "bib/IdFormat.hpp"
#include "bib/app/Badge.hpp"
#include "bib/app/Colors.hpp"
#include "bib/app/RecordText.hpp"
#include "bib/app/StringConversion.hpp"
#include "bib/app/TableRoles.hpp"

namespace bib::app {
    namespace {
        constexpr std::array columnTitles{"Buch-ID", "Titel", "Autor", "ISBN", "Jahr", "Status"};

        // Nur die Strichstärke ist gesetzt, Schriftart und Größe kommen aus der Tabelle.
        QFont emphasizedFont() {
            QFont font;
            font.setWeight(QFont::DemiBold);
            return font;
        }

        QString displayText(const Book& book, BookTableModel::Column column) {
            switch (column) {
                case BookTableModel::Column::Id: return toQString(formatBookId(book.id()));
                case BookTableModel::Column::Title: return toQString(book.title());
                case BookTableModel::Column::Author: return toQString(book.author());
                case BookTableModel::Column::Isbn: return toQString(book.isbn());
                case BookTableModel::Column::Year: return QString::number(book.year());
                case BookTableModel::Column::Status: return statusText(book.status());
            }
            return {};
        }

        QVariant sortValue(const Book& book, BookTableModel::Column column) {
            switch (column) {
                case BookTableModel::Column::Id: return book.id();
                case BookTableModel::Column::Year: return int{book.year()};
                default: return displayText(book, column);
            }
        }
    }

    void BookTableModel::setItems(std::vector<Book> items) {
        beginResetModel();
        items_ = std::move(items);
        endResetModel();
    }

    const Book& BookTableModel::itemAt(int row) const {
        return items_.at(static_cast<std::size_t>(row));
    }

    int BookTableModel::rowCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(items_.size());
    }

    int BookTableModel::columnCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(columnTitles.size());
    }

    QVariant BookTableModel::data(const QModelIndex& index, int role) const {
        if (!checkIndex(index, CheckIndexOption::IndexIsValid)) {
            return {};
        }

        const Book& book = itemAt(index.row());
        const auto column = static_cast<Column>(index.column());
        switch (role) {
            case Qt::DisplayRole: return displayText(book, column);
            case sortRole: return sortValue(book, column);
            case Qt::FontRole: return column == Column::Title ? QVariant(emphasizedFont()) : QVariant();
            case Qt::ForegroundRole:
                return column == Column::Id ? QVariant(QColor(colors::secondaryText)) : QVariant();
            case badgeRole:
                return column == Column::Status ? QVariant::fromValue(badgeFor(book.status())) : QVariant();
            default: return {};
        }
    }

    QVariant BookTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
        if (role != Qt::DisplayRole || orientation != Qt::Horizontal || section < 0 || section >= columnCount()) {
            return {};
        }
        return toQString(columnTitles.at(static_cast<std::size_t>(section)));
    }
}
