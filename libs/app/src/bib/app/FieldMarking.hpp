#ifndef BIBLIOTHEKSVERWALTUNG_FIELDMARKING_HPP
#define BIBLIOTHEKSVERWALTUNG_FIELDMARKING_HPP

class QLabel;
class QString;
class QWidget;

namespace bib::app {
    // Gemeinsame Anzeige von Feldfehlern: roter Rahmen am Feld, Meldung darunter. Die Farben stehen in Theme.cpp.

    void setMarked(QWidget& editor, bool marked);

    // Noch unsichtbares Textfeld für die Meldung. Es gehört parent.
    QLabel* createErrorLabel(const QString& name, QWidget* parent);
}

#endif //BIBLIOTHEKSVERWALTUNG_FIELDMARKING_HPP
