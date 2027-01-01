#include <chrono>
#include <cstdlib>

#include <QApplication>

#include "bib/BinaryStorage.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Logger.hpp"
#include "bib/app/MainWindow.hpp"
#include "bib/app/Startup.hpp"

namespace {
    std::chrono::sys_seconds currentTime() {
        return std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    }
}

int main(int argc, char* argv[]) {
    const QApplication app(argc, argv);
    // Der Name bestimmt auch den Ordner der Daten, siehe dataFolder().
    QApplication::setApplicationName("Bibliotheksverwaltung");

    const auto folder = bib::app::dataFolder();
    bib::BinaryStorage storage(folder, currentTime);
    const bib::Logger logger(folder);
    bib::LibraryService service(storage, currentTime, &logger);
    if (!bib::app::loadLibrary(service)) {
        return EXIT_FAILURE;
    }

    bib::app::MainWindow window(service);
    window.show();
    return QApplication::exec();
}
