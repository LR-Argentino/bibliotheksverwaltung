#ifndef BIBLIOTHEKSVERWALTUNG_STARTUP_HPP
#define BIBLIOTHEKSVERWALTUNG_STARTUP_HPP

#include <filesystem>

namespace bib {
    class LibraryService;
}

namespace bib::app {
    // Ordner "daten" im Bereich, den das Betriebssystem für Daten dieses Programms vorsieht (OE-2.9).
    std::filesystem::path dataFolder();

    // Lädt den Bestand. Bei einem Fehler erscheint ein Dialog, der nur "Beenden" anbietet.
    // Bei false muss sich das Programm beenden, sonst könnte es die Dateien überschreiben.
    bool loadLibrary(LibraryService& service);
}

#endif //BIBLIOTHEKSVERWALTUNG_STARTUP_HPP
