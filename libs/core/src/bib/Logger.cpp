#include "bib/Logger.hpp"

#include <cstdlib>
#include <fstream>
#include <ios>
#include <system_error>

namespace bib {
    namespace fs = std::filesystem;

    namespace {
        constexpr std::string_view logFileName = "protokoll.log";

        bool isRequestedByEnvironment() {
            const char* value = std::getenv("BIB_LOG");
            return value != nullptr && std::string_view(value) == "1";
        }
    }

    // Über ".." statt parent_path(), denn parent_path() von "daten/" ist "daten".
    Logger::Logger(const fs::path& dataFolder)
        : file_((dataFolder / ".." / logFileName).lexically_normal()),
          enabled_(isRequestedByEnvironment()) {}

    void Logger::setEnabled(bool on) { enabled_ = on; }

    void Logger::log(std::string_view operation, std::size_t hits, std::chrono::nanoseconds duration) const {
        if (!enabled_) {
            return;
        }

        // Beim ersten Start fehlt der Ordner noch. Scheitert das Anlegen, scheitert auch das Öffnen.
        std::error_code ignored;
        fs::create_directories(file_.parent_path(), ignored);

        std::ofstream out(file_, std::ios::app);
        const auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(duration);
        out << operation << ": " << hits << " Treffer, " << microseconds.count() << " us\n";
    }
}
