#include "bib/LocalTime.hpp"

#include <ctime>

namespace bib {
    namespace {
        // std::tm zählt die Jahre ab 1900 und die Monate ab 0.
        constexpr int tmBaseYear = 1900;
        constexpr int tmBaseMonth = 1;
    }

    // Nicht std::chrono::current_zone: Das fehlt in der Standardbibliothek von Apple Clang.
    std::chrono::year_month_day localDate(std::chrono::sys_seconds time) {
        const std::time_t seconds = std::chrono::system_clock::to_time_t(time);
        std::tm local{};
#ifdef _WIN32
        localtime_s(&local, &seconds);
#else
        localtime_r(&seconds, &local);
#endif
        return std::chrono::year_month_day{
            std::chrono::year{local.tm_year + tmBaseYear},
            std::chrono::month{static_cast<unsigned>(local.tm_mon + tmBaseMonth)},
            std::chrono::day{static_cast<unsigned>(local.tm_mday)},
        };
    }
}
