#include "bib/app/Startup.hpp"

#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>

#include "bib/LibraryService.hpp"
#include "bib/app/Icons.hpp"
#include "bib/app/StringConversion.hpp"

namespace bib::app {
    std::filesystem::path dataFolder() {
        const QDir programData(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));
        return programData.filesystemPath() / "daten";
    }

    bool loadLibrary(LibraryService& service) {
        const auto loaded = service.load();
        if (loaded.ok()) {
            return true;
        }

        QMessageBox dialog(QMessageBox::Critical, "Fehler", toQString(loaded.message()));
        dialog.setIconPixmap(createMessageIcon(MessageIcon::Error));
        dialog.addButton("Beenden", QMessageBox::AcceptRole);
        dialog.exec();
        return false;
    }
}
