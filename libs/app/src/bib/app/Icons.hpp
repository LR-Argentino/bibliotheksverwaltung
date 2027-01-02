#ifndef BIBLIOTHEKSVERWALTUNG_ICONS_HPP
#define BIBLIOTHEKSVERWALTUNG_ICONS_HPP

#include <QIcon>
#include <QPixmap>

namespace bib::app {
    // Symbole aus dem Mockup, mit Linien gezeichnet statt aus Bilddateien geladen.
    enum class Icon { Loans, Books, Members, Report, Add, Search };

    QIcon createIcon(Icon icon, const char* color);

    // In ausgewählten Einträgen einer Liste erscheint selectedColor.
    QIcon createIcon(Icon icon, const char* color, const char* selectedColor);

    // Rundes Symbol links in einer Meldung.
    enum class MessageIcon { Warning, Question, Error };

    QPixmap createMessageIcon(MessageIcon icon);
}

#endif //BIBLIOTHEKSVERWALTUNG_ICONS_HPP
