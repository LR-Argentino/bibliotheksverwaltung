#include "bib/app/Badge.hpp"

#include <algorithm>

#include <QColor>
#include <QFontMetrics>
#include <QLabel>
#include <QPainter>
#include <QRect>

#include "bib/app/Colors.hpp"

namespace bib::app {
    namespace {
        constexpr int fontPixelSize = 12;
        constexpr int paddingSide = 8;
        constexpr int paddingTop = 2;

        struct BadgeColors {
            const char* background;
            const char* text;
        };

        BadgeColors colorsOf(Badge badge) {
            switch (badge) {
                case Badge::Available: return {colors::available, colors::availableText};
                case Badge::Lent: return {colors::lent, colors::lentText};
                case Badge::Returned: return {colors::returned, colors::returnedText};
            }
            return {colors::surface, colors::text};
        }

        QFont badgeFont(QFont font) {
            font.setPixelSize(fontPixelSize);
            font.setWeight(QFont::Medium);
            return font;
        }
    }

    Badge badgeFor(BookStatus status) {
        return status == BookStatus::Available ? Badge::Available : Badge::Lent;
    }

    Badge badgeFor(TransactionType type) {
        return type == TransactionType::Lend ? Badge::Lent : Badge::Returned;
    }

    QLabel* createBadge(QWidget* parent) {
        auto* label = new QLabel(parent);
        label->setTextFormat(Qt::PlainText);
        label->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
        return label;
    }

    void showBadge(QLabel& label, Badge badge, const QString& text) {
        const auto [background, foreground] = colorsOf(badge);
        label.setText(text);
        label.setStyleSheet(QString("background: %1; color: %2; border-radius: 9px; padding: %3px %4px; "
                                    "font-size: %5px; font-weight: 500;")
                                .arg(background, foreground)
                                .arg(paddingTop)
                                .arg(paddingSide)
                                .arg(fontPixelSize));
    }

    void paintBadge(QPainter& painter, const QRect& area, const QFont& font, Badge badge, const QString& text) {
        const QFont usedFont = badgeFont(font);
        const QFontMetrics metrics(usedFont);
        QRect shape(0, 0, std::min(metrics.horizontalAdvance(text) + 2 * paddingSide, area.width()),
                    metrics.height() + 2 * paddingTop);
        shape.moveCenter(area.center());
        shape.moveLeft(area.left());
        const auto [background, foreground] = colorsOf(badge);

        painter.save();
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(background));
        painter.drawRoundedRect(shape, shape.height() / 2.0, shape.height() / 2.0);
        painter.setPen(QColor(foreground));
        painter.setFont(usedFont);
        painter.drawText(shape, Qt::AlignCenter, text);
        painter.restore();
    }
}
