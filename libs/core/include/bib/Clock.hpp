#ifndef BIBLIOTHEKSVERWALTUNG_CLOCK_HPP
#define BIBLIOTHEKSVERWALTUNG_CLOCK_HPP

#include <chrono>
#include <functional>

namespace bib {
    // Liefert den aktuellen Zeitpunkt. Tests übergeben eine Uhr mit fester Zeit.
    using Clock = std::function<std::chrono::sys_seconds()>;
}

#endif //BIBLIOTHEKSVERWALTUNG_CLOCK_HPP
