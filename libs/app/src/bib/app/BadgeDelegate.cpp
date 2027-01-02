#include "bib/app/BadgeDelegate.hpp"

#include <utility>

#include <QApplication>
#include <QStyle>

#include "bib/app/Badge.hpp"
#include "bib/app/TableRoles.hpp"

namespace bib::app {
    namespace {
        // Bündig mit dem Text der anderen Zellen: "padding" aus Theme.cpp und der feste Textabstand von Qt.
        constexpr int cellPadding = 12;
    }

    void BadgeDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const {
        const QVariant badge = index.data(badgeRole);
        if (!badge.isValid()) {
            QStyledItemDelegate::paint(painter, option, index);
            return;
        }
        QStyleOptionViewItem cell = option;
        initStyleOption(&cell, index);
        // Erst die leere Zelle mit Auswahl und Trennlinie, darauf das Schild.
        const QString text = std::exchange(cell.text, QString());
        const QStyle* const style = cell.widget != nullptr ? cell.widget->style() : QApplication::style();
        style->drawControl(QStyle::CE_ItemViewItem, &cell, painter, cell.widget);
        paintBadge(*painter, cell.rect.adjusted(cellPadding, 0, -cellPadding, 0), cell.font, badge.value<Badge>(), text);
    }
}
