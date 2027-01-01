#ifndef BIBLIOTHEKSVERWALTUNG_TESTTIME_HPP
#define BIBLIOTHEKSVERWALTUNG_TESTTIME_HPP

#include <chrono>
#include <ctime>

namespace bib::test {
    // Zeitpunkt, an dem die Uhr dieses Rechners in Ortszeit das angegebene Datum zeigt.
    inline std::chrono::sys_seconds localTime(int year, int month, int day, int hour, int minute, int second) {
        std::tm local{};
        local.tm_year = year - 1900;
        local.tm_mon = month - 1;
        local.tm_mday = day;
        local.tm_hour = hour;
        local.tm_min = minute;
        local.tm_sec = second;
        local.tm_isdst = -1;
        return std::chrono::sys_seconds(std::chrono::seconds(std::mktime(&local)));
    }
}

#endif //BIBLIOTHEKSVERWALTUNG_TESTTIME_HPP
