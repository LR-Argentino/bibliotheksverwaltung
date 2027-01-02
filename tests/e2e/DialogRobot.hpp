#ifndef BIBLIOTHEKSVERWALTUNG_DIALOGROBOT_HPP
#define BIBLIOTHEKSVERWALTUNG_DIALOGROBOT_HPP

#include <chrono>
#include <deque>
#include <functional>
#include <utility>

#include <QAbstractButton>
#include <QApplication>
#include <QDialog>
#include <QMessageBox>
#include <QTimer>

// Bedient modale Dialoge. Ein Dialog hält den Test an, bis er geschlossen wird, deshalb arbeitet der Roboter
// zeitgesteuert nebenher. Jeder Schritt gehört zu einem Dialog, in der Reihenfolge ihres Erscheinens.
class DialogRobot {
public:
    using Step = std::function<void(QDialog&)>;

    DialogRobot() {
        QObject::connect(&timer_, &QTimer::timeout, &timer_, [this] { handleOpenDialog(); });
        timer_.start(std::chrono::milliseconds(5));
    }

    void expect(Step step) { steps_.push_back(std::move(step)); }

    // true, wenn genau die erwarteten Dialoge erschienen sind.
    bool sawExactlyExpectedDialogs() const { return steps_.empty() && unexpected_ == 0; }

private:
    void handleOpenDialog() {
        auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if (dialog == nullptr || !dialog->isVisible()) {
            return;
        }
        if (steps_.empty()) {
            // Ohne diese Zeile bliebe der Test bei einem unerwarteten Dialog für immer stehen.
            ++unexpected_;
            dialog->reject();
            return;
        }
        const Step step = std::move(steps_.front());
        steps_.pop_front();
        step(*dialog);
    }

    QTimer timer_;
    std::deque<Step> steps_;
    int unexpected_ = 0;
};

// Klickt den Knopf mit dieser Beschriftung. Fehlt er, wird der Dialog abgebrochen.
inline void clickButton(QDialog& dialog, const QString& text) {
    for (QAbstractButton* button : dialog.findChildren<QAbstractButton*>()) {
        if (button->text() == text) {
            button->click();
            return;
        }
    }
    qWarning("Knopf nicht gefunden: %s", qPrintable(text));
    dialog.reject();
}

#endif //BIBLIOTHEKSVERWALTUNG_DIALOGROBOT_HPP
