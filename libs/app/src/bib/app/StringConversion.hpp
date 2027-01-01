#ifndef BIBLIOTHEKSVERWALTUNG_STRINGCONVERSION_HPP
#define BIBLIOTHEKSVERWALTUNG_STRINGCONVERSION_HPP

#include <string>
#include <string_view>

#include <QString>

namespace bib::app {
    // Einzige Stelle für die Umwandlung zwischen Anwendungslogik (UTF-8) und Oberfläche (QString).
    QString toQString(std::string_view text);
    std::string toStdString(const QString& text);
}

#endif //BIBLIOTHEKSVERWALTUNG_STRINGCONVERSION_HPP
