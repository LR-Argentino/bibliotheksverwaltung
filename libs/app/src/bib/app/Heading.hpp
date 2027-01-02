#ifndef BIBLIOTHEKSVERWALTUNG_HEADING_HPP
#define BIBLIOTHEKSVERWALTUNG_HEADING_HPP

class QLabel;
class QString;
class QWidget;

namespace bib::app {
    // Überschrift einer Ansicht, in allen Ansichten gleich gestaltet. Sie gehört parent.
    QLabel* createHeading(const QString& title, QWidget* parent);
}

#endif //BIBLIOTHEKSVERWALTUNG_HEADING_HPP
