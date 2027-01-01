#ifndef BIBLIOTHEKSVERWALTUNG_TABLEROLES_HPP
#define BIBLIOTHEKSVERWALTUNG_TABLEROLES_HPP

#include <QtCore/qnamespace.h>

namespace bib::app {
    // Unter dieser Rolle liefern die Tabellenmodelle den Wert, nach dem sortiert wird.
    // Er weicht vom angezeigten Text ab, wo Text falsch sortieren würde: "B-100000" stünde vor "B-99999".
    inline constexpr int sortRole = Qt::UserRole;
}

#endif //BIBLIOTHEKSVERWALTUNG_TABLEROLES_HPP
