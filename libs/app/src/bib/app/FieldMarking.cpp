#include "bib/app/FieldMarking.hpp"

#include <QLabel>
#include <QSizePolicy>
#include <QString>
#include <QStyle>

namespace bib::app {
    namespace {
        constexpr auto invalidProperty = "invalid";
    }

    void setMarked(QWidget& editor, bool marked) {
        editor.setProperty(invalidProperty, marked);
        // Qt wertet das Stylesheet nach einer geänderten Property nicht von selbst neu aus.
        editor.style()->unpolish(&editor);
        editor.style()->polish(&editor);
    }

    QLabel* createErrorLabel(const QString& name, QWidget* parent) {
        auto* error = new QLabel(parent);
        error->setObjectName(name);
        error->setProperty("errorText", true);
        error->setTextFormat(Qt::PlainText);
        error->setWordWrap(true);
        // Ohne Expanding wäre die Meldung unter einem schmalen Feld zu schmal und würde abgeschnitten.
        error->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        error->hide();
        return error;
    }
}
