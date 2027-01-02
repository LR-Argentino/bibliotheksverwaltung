#ifndef BIBLIOTHEKSVERWALTUNG_THEME_HPP
#define BIBLIOTHEKSVERWALTUNG_THEME_HPP

class QPushButton;
class QVBoxLayout;
class QWidget;

namespace bib::app {
    // Gestaltet das ganze Programm: immer hell, auf macOS und Windows gleich.
    // Einmal aufrufen, nachdem QApplication erzeugt ist und bevor das erste Fenster entsteht.
    void applyTheme();

    enum class ButtonStyle {
        // Die wichtigste Aktion, blau gefüllt.
        Primary,
        // Öffnet eine Rückfrage zum Löschen, rote Schrift.
        Danger,
        // Löscht endgültig, rot gefüllt.
        DangerConfirm
    };

    // Ohne Aufruf ist ein Knopf weiß.
    void setButtonStyle(QPushButton& button, ButtonStyle style);

    // Layout einer Ansicht mit den Abständen, die in allen Ansichten gleich sind.
    QVBoxLayout* createPageLayout(QWidget* page);
}

#endif //BIBLIOTHEKSVERWALTUNG_THEME_HPP
