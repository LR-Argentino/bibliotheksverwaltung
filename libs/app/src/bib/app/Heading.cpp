#include "bib/app/Heading.hpp"

#include <QFont>
#include <QLabel>

namespace bib::app {
    namespace {
        constexpr int headingPixelSize = 22;
    }

    QLabel* createHeading(const QString& title, QWidget* parent) {
        auto* heading = new QLabel(title, parent);
        heading->setObjectName("heading");
        QFont font = heading->font();
        font.setPixelSize(headingPixelSize);
        font.setBold(true);
        heading->setFont(font);
        return heading;
    }
}
