#ifndef BIBLIOTHEKSVERWALTUNG_MESSAGEDIALOGS_HPP
#define BIBLIOTHEKSVERWALTUNG_MESSAGEDIALOGS_HPP

#include <QString>

#include "bib/Result.hpp"
#include "bib/app/StringConversion.hpp"

class QWidget;

namespace bib::app {
    // Modaler Dialog mit genau diesem Text und "OK".
    void showMessage(QWidget* parent, const QString& title, const QString& message);

    // Fragt vor dem Löschen nach. true nur nach einem Klick auf "Löschen".
    bool confirmDeletion(QWidget* parent, const QString& question, const QString& explanation);

    // Zeigt die Meldung eines gescheiterten Aufrufs. Bei Feldfehlern steht der Text nur in fieldErrors().
    template <typename T>
    void showFailure(QWidget* parent, const QString& title, const Result<T>& result) {
        QString message = toQString(result.message());
        for (const FieldError& error : result.fieldErrors()) {
            message += (message.isEmpty() ? "" : "\n") + toQString(error.message);
        }
        showMessage(parent, title, message);
    }
}

#endif //BIBLIOTHEKSVERWALTUNG_MESSAGEDIALOGS_HPP
