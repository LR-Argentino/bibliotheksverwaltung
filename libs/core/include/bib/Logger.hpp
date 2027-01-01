#ifndef BIBLIOTHEKSVERWALTUNG_LOGGER_HPP
#define BIBLIOTHEKSVERWALTUNG_LOGGER_HPP

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <string_view>

namespace bib {
    // Schreibt auf Wunsch eine Textzeile je Aufruf in protokoll.log neben dem Datenordner.
    class Logger {
    public:
        // Mit der Umgebungsvariable BIB_LOG=1 ist die Protokollierung von Anfang an eingeschaltet.
        explicit Logger(const std::filesystem::path& dataFolder);

        void setEnabled(bool on);

        // Lässt sich die Datei nicht schreiben, entfällt der Eintrag ohne Fehler.
        void log(std::string_view operation, std::size_t hits, std::chrono::nanoseconds duration) const;

    private:
        std::filesystem::path file_;
        bool enabled_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_LOGGER_HPP
