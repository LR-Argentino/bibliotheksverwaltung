#include "bib/app/MemberTableModel.hpp"

#include <array>
#include <cstddef>
#include <utility>

#include <QColor>
#include <QFont>
#include <QString>

#include "bib/IdFormat.hpp"
#include "bib/app/Colors.hpp"
#include "bib/app/StringConversion.hpp"
#include "bib/app/TableRoles.hpp"

namespace bib::app {
    namespace {
        constexpr std::array columnTitles{"Ausweis-Nr.", "Name", "E-Mail"};

        // Nur die Strichstärke ist gesetzt, Schriftart und Größe kommen aus der Tabelle.
        QFont emphasizedFont() {
            QFont font;
            font.setWeight(QFont::DemiBold);
            return font;
        }

        QString displayText(const Member& member, MemberTableModel::Column column) {
            switch (column) {
                case MemberTableModel::Column::Id: return toQString(formatMemberId(member.id()));
                case MemberTableModel::Column::Name: return toQString(member.firstName() + ' ' + member.lastName());
                case MemberTableModel::Column::Email: return toQString(member.email());
            }
            return {};
        }

        QVariant sortValue(const Member& member, MemberTableModel::Column column) {
            switch (column) {
                case MemberTableModel::Column::Id: return member.id();
                default: return displayText(member, column);
            }
        }
    }

    void MemberTableModel::setItems(std::vector<Member> items) {
        beginResetModel();
        items_ = std::move(items);
        endResetModel();
    }

    const Member& MemberTableModel::itemAt(int row) const {
        return items_.at(static_cast<std::size_t>(row));
    }

    int MemberTableModel::rowCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(items_.size());
    }

    int MemberTableModel::columnCount(const QModelIndex& parent) const {
        return parent.isValid() ? 0 : static_cast<int>(columnTitles.size());
    }

    QVariant MemberTableModel::data(const QModelIndex& index, int role) const {
        if (!checkIndex(index, CheckIndexOption::IndexIsValid)) {
            return {};
        }

        const Member& member = itemAt(index.row());
        const auto column = static_cast<Column>(index.column());
        switch (role) {
            case Qt::DisplayRole: return displayText(member, column);
            case sortRole: return sortValue(member, column);
            case Qt::FontRole: return column == Column::Name ? QVariant(emphasizedFont()) : QVariant();
            case Qt::ForegroundRole:
                return column == Column::Id ? QVariant(QColor(colors::secondaryText)) : QVariant();
            default: return {};
        }
    }

    QVariant MemberTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
        if (role != Qt::DisplayRole || orientation != Qt::Horizontal || section < 0 || section >= columnCount()) {
            return {};
        }
        return toQString(columnTitles.at(static_cast<std::size_t>(section)));
    }
}
