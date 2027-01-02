#ifndef BIBLIOTHEKSVERWALTUNG_BADGEDELEGATE_HPP
#define BIBLIOTHEKSVERWALTUNG_BADGEDELEGATE_HPP

#include <QStyledItemDelegate>

namespace bib::app {
    // Zeichnet die Zellen einer Tabelle. Liefert das Modell unter badgeRole ein Badge, steht der Text in einem Schild.
    class BadgeDelegate final : public QStyledItemDelegate {
        Q_OBJECT

    public:
        using QStyledItemDelegate::QStyledItemDelegate;

        void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_BADGEDELEGATE_HPP
