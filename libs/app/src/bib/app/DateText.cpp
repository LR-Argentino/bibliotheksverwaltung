#include "bib/app/DateText.hpp"

#include <QDateTime>

namespace bib::app {
    QString dateText(std::chrono::sys_seconds time) {
        return QDateTime::fromSecsSinceEpoch(time.time_since_epoch().count()).toString(dateFormat);
    }

    QDate toQDate(std::chrono::year_month_day date) {
        return {static_cast<int>(date.year()), static_cast<int>(static_cast<unsigned>(date.month())),
                static_cast<int>(static_cast<unsigned>(date.day()))};
    }

    std::chrono::year_month_day toYearMonthDay(QDate date) {
        return std::chrono::year(date.year()) / date.month() / date.day();
    }
}
