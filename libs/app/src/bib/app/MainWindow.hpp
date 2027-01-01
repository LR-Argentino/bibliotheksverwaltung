#ifndef BIBLIOTHEKSVERWALTUNG_MAINWINDOW_HPP
#define BIBLIOTHEKSVERWALTUNG_MAINWINDOW_HPP

#include <chrono>
#include <optional>

#include <QMainWindow>

class QLabel;
class QListWidget;
class QStackedWidget;

namespace bib {
    class LibraryService;
}

namespace bib::app {
    // Hauptfenster: links die Navigationsleiste, rechts die gewählte Ansicht, unten die Statusleiste.
    class MainWindow : public QMainWindow {
        Q_OBJECT

    public:
        // In der Reihenfolge der Navigationsleiste.
        enum class View { Loans, Books, Members, Report };

        explicit MainWindow(const LibraryService& service, QWidget* parent = nullptr);

        // Wechselt die Ansicht und markiert ihren Eintrag in der Navigationsleiste.
        void showView(View view);

        // Zeigt den Zeitpunkt in Ortszeit. Leer bedeutet: noch nie gespeichert.
        void updateStatusBar(const std::optional<std::chrono::sys_seconds>& lastSaved);

    private:
        // Muss in der Reihenfolge von View aufgerufen werden.
        void addView(const QString& title, QWidget* view);

        QListWidget* navigation_;
        QStackedWidget* views_;
        QLabel* lastSaved_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MAINWINDOW_HPP
