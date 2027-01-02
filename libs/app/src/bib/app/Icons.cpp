#include "bib/app/Icons.hpp"

#include <QColor>
#include <QGuiApplication>
#include <QPainter>
#include <QPainterPath>
#include <QPen>

#include "bib/app/Colors.hpp"

namespace bib::app {
    namespace {
        // Alle Symbole sind auf einem Feld von 24 x 24 entworfen.
        constexpr int gridSize = 24;
        constexpr int iconSize = 18;
        constexpr double lineWidth = 1.8;
        constexpr int messageIconSize = 36;
        constexpr int messageSymbolSize = 20;
        constexpr double messageLineWidth = 2;

        void addLine(QPainterPath& path, QPointF from, QPointF to) {
            path.moveTo(from);
            path.lineTo(to);
        }

        QPainterPath pathOf(Icon icon) {
            QPainterPath path;
            switch (icon) {
                case Icon::Loans:
                    addLine(path, {7, 7}, {20, 7});
                    path.lineTo(17, 4);
                    addLine(path, {17, 17}, {4, 17});
                    path.lineTo(7, 20);
                    break;
                case Icon::Books:
                    path.moveTo(4, 19.5);
                    path.arcTo(4, 17, 5, 5, 180, -90);
                    path.lineTo(20, 17);
                    path.lineTo(20, 3);
                    path.lineTo(6.5, 3);
                    path.arcTo(4, 3, 5, 5, 90, 90);
                    path.closeSubpath();
                    break;
                case Icon::Members:
                    path.addEllipse(QPointF(9, 8), 4, 4);
                    path.moveTo(2, 21);
                    path.cubicTo(2, 17, 5, 15, 9, 15);
                    path.cubicTo(13, 15, 16, 17, 16, 21);
                    path.moveTo(17, 11);
                    path.arcTo(14, 5, 6, 6, 270, 180);
                    path.moveTo(22, 21);
                    path.cubicTo(22, 18, 20, 16, 17, 16);
                    break;
                case Icon::Report:
                    addLine(path, {4, 20}, {4, 10});
                    addLine(path, {10, 20}, {10, 4});
                    addLine(path, {16, 20}, {16, 13});
                    addLine(path, {22, 20}, {2, 20});
                    break;
                case Icon::Add:
                    addLine(path, {12, 5}, {12, 19});
                    addLine(path, {5, 12}, {19, 12});
                    break;
                case Icon::Search:
                    path.addEllipse(QPointF(11, 11), 7, 7);
                    addLine(path, {20, 20}, {16, 16});
                    break;
            }
            return path;
        }

        QPainterPath pathOf(MessageIcon icon) {
            QPainterPath path;
            switch (icon) {
                case MessageIcon::Warning:
                    addLine(path, {12, 3}, {2, 20});
                    path.lineTo(22, 20);
                    path.closeSubpath();
                    addLine(path, {12, 10}, {12, 14});
                    addLine(path, {12, 17}, {12.01, 17});
                    break;
                case MessageIcon::Question:
                    path.addEllipse(QPointF(12, 12), 9, 9);
                    path.moveTo(9.5, 9);
                    path.arcTo(9.5, 6.5, 5, 5, 180, -246);
                    path.cubicTo(12.4, 11.6, 12, 12.2, 12, 12.9);
                    path.lineTo(12, 13.5);
                    addLine(path, {12, 17}, {12.01, 17});
                    break;
                case MessageIcon::Error:
                    path.addEllipse(QPointF(12, 12), 9, 9);
                    addLine(path, {15, 9}, {9, 15});
                    addLine(path, {9, 9}, {15, 15});
                    break;
            }
            return path;
        }

        // Durchsichtiges Bild, das auch auf einem hochauflösenden Bildschirm scharf ist.
        QPixmap createPixmap(int size) {
            const double ratio = qGuiApp->devicePixelRatio();
            QPixmap pixmap(QSize(size, size) * ratio);
            pixmap.setDevicePixelRatio(ratio);
            pixmap.fill(Qt::transparent);
            return pixmap;
        }

        void drawPath(QPainter& painter, const QPainterPath& path, const QRectF& area, const char* color, double width) {
            painter.save();
            painter.translate(area.topLeft());
            painter.scale(area.width() / gridSize, area.height() / gridSize);
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(QColor(color), width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            painter.drawPath(path);
            painter.restore();
        }

        QPixmap drawIcon(Icon icon, const char* color) {
            QPixmap pixmap = createPixmap(iconSize);
            QPainter painter(&pixmap);
            painter.setRenderHint(QPainter::Antialiasing);
            drawPath(painter, pathOf(icon), QRectF(0, 0, iconSize, iconSize), color, lineWidth);
            return pixmap;
        }
    }

    QIcon createIcon(Icon icon, const char* color) {
        return createIcon(icon, color, color);
    }

    QIcon createIcon(Icon icon, const char* color, const char* selectedColor) {
        QIcon result(drawIcon(icon, color));
        result.addPixmap(drawIcon(icon, selectedColor), QIcon::Selected);
        return result;
    }

    QPixmap createMessageIcon(MessageIcon icon) {
        const char* surface = colors::lent;
        const char* line = colors::warningIcon;
        if (icon == MessageIcon::Question) {
            surface = colors::returned;
            line = colors::returnedText;
        } else if (icon == MessageIcon::Error) {
            surface = colors::errorIconSurface;
            line = colors::danger;
        }

        QPixmap pixmap = createPixmap(messageIconSize);
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(surface));
        painter.drawEllipse(0, 0, messageIconSize, messageIconSize);
        constexpr double offset = (messageIconSize - messageSymbolSize) / 2.0;
        drawPath(painter, pathOf(icon), QRectF(offset, offset, messageSymbolSize, messageSymbolSize), line,
                 messageLineWidth);
        return pixmap;
    }
}
