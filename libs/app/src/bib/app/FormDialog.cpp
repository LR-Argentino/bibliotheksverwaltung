#include "bib/app/FormDialog.hpp"

#include <algorithm>

#include <QDialogButtonBox>
#include <QFocusEvent>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStyle>
#include <QVBoxLayout>
#include <QtLogging>

#include "bib/app/StringConversion.hpp"

namespace bib::app {
    namespace {
        constexpr int dialogWidth = 600;
        constexpr auto invalidProperty = "invalid";

        // Farben aus dem Mockup. Die Textfarbe steht dabei, damit sie auch im dunklen Modus lesbar bleibt.
        constexpr auto styleSheetText = R"(
            QLineEdit[invalid="true"], QSpinBox[invalid="true"] {
                border: 1px solid #B42318;
                background: #FFF8F7;
                color: #1D2330;
            }
            QLabel[errorText="true"] { color: #D92D20; }
        )";

        void setMarked(QWidget& editor, bool marked) {
            editor.setProperty(invalidProperty, marked);
            // Qt wertet das Stylesheet nach einer geänderten Property nicht von selbst neu aus.
            editor.style()->unpolish(&editor);
            editor.style()->polish(&editor);
        }
    }

    FormDialog::FormDialog(const QString& title, const QString& idLabel, QWidget* parent)
        : QDialog(parent), id_(new QLineEdit(this)), form_(new QFormLayout), saveButton_(new QPushButton("Speichern", this)) {
        setWindowTitle(title);
        setStyleSheet(styleSheetText);

        id_->setObjectName("id");
        id_->setReadOnly(true);
        // Mit Tab geht es direkt zum ersten Eingabefeld, kopieren lässt sich die ID trotzdem.
        id_->setFocusPolicy(Qt::ClickFocus);
        setId("Wird automatisch vergeben.");
        form_->addRow(idLabel, id_);
        form_->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);

        saveButton_->setObjectName("save");
        saveButton_->setDefault(true);
        auto* cancelButton = new QPushButton("Abbrechen", this);
        cancelButton->setObjectName("cancel");
        cancelButton->setAutoDefault(false);

        auto* buttons = new QDialogButtonBox(this);
        buttons->addButton(cancelButton, QDialogButtonBox::RejectRole);
        buttons->addButton(saveButton_, QDialogButtonBox::AcceptRole);
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

        auto* layout = new QVBoxLayout(this);
        layout->addLayout(form_);
        layout->addWidget(new QLabel("* Pflichtfeld", this));
        layout->addStretch();
        layout->addWidget(buttons);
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

        auto* error = new QLabel(this);
        error->setObjectName(name + "Error");
        error->setProperty("errorText", true);
        error->setWordWrap(true);
        // Ohne Expanding wäre die Meldung unter einem schmalen Feld zu schmal und würde abgeschnitten.
        error->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        error->hide();

        auto* caption = new QLabel(label, this);
        caption->setBuddy(editor);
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
