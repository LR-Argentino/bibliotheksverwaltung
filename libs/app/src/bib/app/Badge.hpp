#ifndef BIBLIOTHEKSVERWALTUNG_BADGE_HPP
#define BIBLIOTHEKSVERWALTUNG_BADGE_HPP

#include <QFont>
#include <QString>

#include "bib/BookStatus.hpp"
#include "bib/TransactionType.hpp"

class QLabel;
class QPainter;
class QRect;
class QWidget;

namespace bib::app {
    // Farbiges Schild mit runden Ecken, in Tabellen und neben Büchern gleich gestaltet.
    enum class Badge { Available, Lent, Returned };

    Badge badgeFor(BookStatus status);
    Badge badgeFor(TransactionType type);

    // Schild in einer Ansicht. Es gehört parent.
    QLabel* createBadge(QWidget* parent);
    void showBadge(QLabel& label, Badge badge, const QString& text);

    // Schild in einer Tabellenzelle: links in area, in der Höhe mittig.
    void paintBadge(QPainter& painter, const QRect& area, const QFont& font, Badge badge, const QString& text);
}

#endif //BIBLIOTHEKSVERWALTUNG_BADGE_HPP
