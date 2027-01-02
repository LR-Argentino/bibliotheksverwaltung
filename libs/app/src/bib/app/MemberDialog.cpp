#include "bib/app/MemberDialog.hpp"

#include <QLineEdit>

#include "bib/FieldLimits.hpp"
#include "bib/IdFormat.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Member.hpp"
#include "bib/app/StringConversion.hpp"

namespace bib::app {
    MemberDialog::MemberDialog(const LibraryService& service, QWidget* parent)
        : FormDialog("Neue Person", "Ausweis-Nr.", parent), service_(service) {
        firstName_ = addTextField("firstName", "Vorname *", maxNameLength);
        lastName_ = addTextField("lastName", "Nachname *", maxNameLength);
        email_ = addTextField("email", "E-Mail *", maxEmailLength);
        email_->setPlaceholderText("name@example.de");
        MemberDialog::validateFields();
    }

    MemberDialog::MemberDialog(const LibraryService& service, const Member& member, QWidget* parent)
        : MemberDialog(service, parent) {
        const QString id = toQString(formatMemberId(member.id()));
        setWindowTitle("Person bearbeiten – " + id);
        setId(id);
        setStoredText(*firstName_, member.firstName());
        setStoredText(*lastName_, member.lastName());
        setStoredText(*email_, member.email());
        MemberDialog::validateFields();
    }

    void MemberDialog::validateFields() {
        const auto validated = service_.validateMember(input());
        showValidation(validated.ok(), validated.fieldErrors());
    }

    MemberInput MemberDialog::input() const {
        return {
            .firstName = toStdString(firstName_->text()),
            .lastName = toStdString(lastName_->text()),
            .email = toStdString(email_->text()),
        };
    }
}
