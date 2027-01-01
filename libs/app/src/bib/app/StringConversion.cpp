#include "bib/app/StringConversion.hpp"

#include <QUtf8StringView>

namespace bib::app {
    QString toQString(std::string_view text) {
        return QUtf8StringView(text).toString();
    }

    std::string toStdString(const QString& text) {
        return text.toStdString();
    }
}
