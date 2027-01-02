#include "bib/app/MessageDialogs.hpp"

#include <QLabel>
#include <QMessageBox>
#include <QPushButton>

#include "bib/app/Icons.hpp"
#include "bib/app/Theme.hpp"

namespace bib::app {
    namespace {
        // Sonst würde Qt einen Buchtitel wie "<b>Momo</b>" als HTML deuten.
        void showAsPlainText(const QMessageBox& dialog) {
            for (QLabel* label : dialog.findChildren<QLabel*>()) {
                label->setTextFormat(Qt::PlainText);
            }
        }
    }

    void showMessage(QWidget* parent, const QString& title, const QString& message) {
        QMessageBox dialog(QMessageBox::Warning, title, message, QMessageBox::NoButton, parent);
        dialog.setIconPixmap(createMessageIcon(MessageIcon::Warning));
        setButtonStyle(*dialog.addButton("OK", QMessageBox::AcceptRole), ButtonStyle::Primary);
        showAsPlainText(dialog);
        dialog.exec();
    }

    bool confirmDeletion(QWidget* parent, const QString& question, const QString& explanation) {
        QMessageBox dialog(QMessageBox::Question, "Löschen bestätigen", question, QMessageBox::NoButton, parent);
        dialog.setInformativeText(explanation);
        dialog.setIconPixmap(createMessageIcon(MessageIcon::Question));
        // Hebt die Frage in Theme.cpp vom Text darunter ab.
        dialog.setProperty("question", true);
        QPushButton* const deleteButton = dialog.addButton("Löschen", QMessageBox::AcceptRole);
        setButtonStyle(*deleteButton, ButtonStyle::DangerConfirm);
        QPushButton* const cancelButton = dialog.addButton("Abbrechen", QMessageBox::RejectRole);
        // Die Eingabetaste und Esc brechen ab.
        dialog.setDefaultButton(cancelButton);
        dialog.setEscapeButton(cancelButton);
        showAsPlainText(dialog);
        dialog.exec();
        return dialog.clickedButton() == deleteButton;
    }
}
