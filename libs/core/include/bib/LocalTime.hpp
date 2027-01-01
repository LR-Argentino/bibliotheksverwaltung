#ifndef BIBLIOTHEKSVERWALTUNG_LOCALTIME_HPP
#define BIBLIOTHEKSVERWALTUNG_LOCALTIME_HPP

#include <chrono>

namespace bib {
    // Das Datum, das der Kalender an diesem Rechner zu diesem Zeitpunkt zeigt.
    std::chrono::year_month_day localDate(std::chrono::sys_seconds time);
}

#endif //BIBLIOTHEKSVERWALTUNG_LOCALTIME_HPP
