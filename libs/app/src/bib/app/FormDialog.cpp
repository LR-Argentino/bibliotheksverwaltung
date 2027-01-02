#include "bib/app/FormDialog.hpp"

#include <algorithm>

#include <QDialogButtonBox>
#include <QFocusEvent>
#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QtLogging>

#include "bib/app/FieldMarking.hpp"
#include "bib/app/StringConversion.hpp"
#include "bib/app/Theme.hpp"

namespace bib::app {
    namespace {
        constexpr int dialogWidth = 600;
        constexpr int sideMargin = 24;
        constexpr int rowSpacing = 14;
        constexpr int fieldHeight = 36;

        // Steht in der Mitte des Felds, auch wenn darunter noch eine Meldung erscheint.
        QLabel* createCaption(const QString& text, QWidget* field, QWidget* parent) {
            auto* caption = new QLabel(text, parent);
            caption->setBuddy(field);
            caption->setFixedHeight(fieldHeight);
            return caption;
        }
    }

    FormDialog::FormDialog(const QString& title, const QString& idLabel, QWidget* parent)
        : QDialog(parent), id_(new QLineEdit(this)), form_(new QFormLayout), saveButton_(new QPushButton("Speichern", this)) {
        setWindowTitle(title);

        id_->setObjectName("id");
        id_->setReadOnly(true);
        // Mit Tab geht es direkt zum ersten Eingabefeld, kopieren lässt sich die ID trotzdem.
        id_->setFocusPolicy(Qt::ClickFocus);
        setId("Wird automatisch vergeben.");
        form_->addRow(createCaption(idLabel, id_, this), id_);
        form_->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
        form_->setLabelAlignment(Qt::AlignLeft | Qt::AlignTop);
        form_->setVerticalSpacing(rowSpacing);

        saveButton_->setObjectName("save");
        saveButton_->setDefault(true);
        setButtonStyle(*saveButton_, ButtonStyle::Primary);
        auto* cancelButton = new QPushButton("Abbrechen", this);
        cancelButton->setObjectName("cancel");
        cancelButton->setAutoDefault(false);

        auto* buttons = new QDialogButtonBox(this);
        buttons->addButton(cancelButton, QDialogButtonBox::RejectRole);
        buttons->addButton(saveButton_, QDialogButtonBox::AcceptRole);
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

        auto* hint = new QLabel("* Pflichtfeld", this);
        hint->setProperty("textStyle", "caption");
        auto* body = new QVBoxLayout;
        body->setContentsMargins(sideMargin, 20, sideMargin, 20);
        body->setSpacing(rowSpacing);
        body->addLayout(form_);
        body->addWidget(hint);
        body->addStretch();

        // Abgesetzte Leiste für die Knöpfe, über die ganze Breite.
        auto* footer = new QFrame(this);
        footer->setObjectName("footer");
        auto* footerLayout = new QVBoxLayout(footer);
        footerLayout->setContentsMargins(sideMargin, 16, sideMargin, 16);
        footerLayout->addWidget(buttons);

        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins({});
        layout->setSpacing(0);
        layout->addLayout(body, 1);
        layout->addWidget(footer);
        setMinimumWidth(dialogWidth);
    }

    void FormDialog::markInvalid(std::string_view field, std::string_view message) {
        saveButton_->setEnabled(false);
        Field* const found = findField(field);
        if (found == nullptr) {
            qWarning("Unbekanntes Feld: %s", std::string(field).c_str());
            return;
        }
        setMarked(*found->editor, true);
        found->error->setText(toQString(message));
        found->error->show();
        growToFit();
    }

    void FormDialog::setId(const QString& id) {
        id_->setText(id);
    }

    QLineEdit* FormDialog::addTextField(const std::string& name, const QString& label, std::size_t maxLength) {
        auto* field = new QLineEdit(this);
        field->setMaxLength(static_cast<int>(maxLength));
        addField(name, label, field);
        connect(field, &QLineEdit::textEdited, this, [this, name] { fieldEdited(name); });
        return field;
    }

    void FormDialog::addField(const std::string& name, const QString& label, QWidget* editor) {
        editor->setObjectName(name);
        editor->installEventFilter(this);

        auto* error = createErrorLabel(toQString(name + "Error"), this);

        QLabel* const caption = createCaption(label, editor, this);
        auto* column = new QVBoxLayout;
        column->addWidget(editor);
        column->addWidget(error);
        form_->addRow(caption, column);

        // Die Knöpfe entstehen vor den Feldern. Ohne diese Zeile kämen sie auch mit Tab zuerst.
        setTabOrder(fields_.empty() ? id_ : fields_.back().editor, editor);
        fields_.push_back({.name = name, .editor = editor, .error = error});
    }

    void FormDialog::fieldEdited(std::string_view name) {
        if (Field* const field = findField(name)) {
            field->visited = true;
        }
        validateFields();
    }

    void FormDialog::setStoredText(QLineEdit& field, std::string_view text) {
        const QString stored = toQString(text);
        // maxLength zählt ein Emoji doppelt, die Regel in bib_core nur einmal. Deshalb kann Gespeichertes länger sein.
        field.setMaxLength(std::max(field.maxLength(), static_cast<int>(stored.size())));
        field.setText(stored);
    }

    void FormDialog::showValidation(bool valid, const std::vector<FieldError>& errors) {
        for (const Field& field : fields_) {
            setMarked(*field.editor, false);
            field.error->hide();
        }
        saveButton_->setEnabled(valid);
        for (const FieldError& error : errors) {
            const Field* const field = findField(error.field);
            if (field == nullptr || field->visited) {
                markInvalid(error.field, error.message);
            }
        }
    }

    void FormDialog::growToFit() {
        // Vor dem Öffnen bestimmt Qt die Größe selbst.
        if (!isVisible()) {
            return;
        }
        layout()->activate();
        resize(width(), std::max(height(), layout()->totalHeightForWidth(width())));
    }

    bool FormDialog::eventFilter(QObject* watched, QEvent* event) {
        if (event->type() == QEvent::FocusOut) {
            // Ein Wechsel in ein anderes Programm oder Menü zählt nicht als Verlassen.
            const Qt::FocusReason reason = static_cast<QFocusEvent*>(event)->reason();
            const auto field = std::ranges::find(fields_, watched, &Field::editor);
            if (field != fields_.end() && reason != Qt::ActiveWindowFocusReason && reason != Qt::PopupFocusReason) {
                fieldEdited(field->name);
            }
        }
        return QDialog::eventFilter(watched, event);
    }

    FormDialog::Field* FormDialog::findField(std::string_view name) {
        const auto field = std::ranges::find(fields_, name, &Field::name);
        return field == fields_.end() ? nullptr : &*field;
    }
}
