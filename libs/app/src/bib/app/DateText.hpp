#ifndef BIBLIOTHEKSVERWALTUNG_DATETEXT_HPP
#define BIBLIOTHEKSVERWALTUNG_DATETEXT_HPP

#include <chrono>

#include <QDate>
#include <QString>

namespace bib::app {
    // Einheitliche Schreibweise aller Daten, z. B. "07.12.2026".
    inline constexpr auto dateFormat = "dd.MM.yyyy";

    // Datum in Ortszeit.
    QString dateText(std::chrono::sys_seconds time);

    // Umwandlung zwischen Anwendungslogik und Oberfläche.
    QDate toQDate(std::chrono::year_month_day date);
    std::chrono::year_month_day toYearMonthDay(QDate date);
}

#endif //BIBLIOTHEKSVERWALTUNG_DATETEXT_HPP
