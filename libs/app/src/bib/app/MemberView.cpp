#include "bib/app/MemberView.hpp"

#include <QHeaderView>

#include "bib/Book.hpp"
#include "bib/IdFormat.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Member.hpp"
#include "bib/app/DateText.hpp"
#include "bib/app/MemberDialog.hpp"
#include "bib/app/MemberTableModel.hpp"
#include "bib/app/MessageDialogs.hpp"
#include "bib/app/RecordText.hpp"
#include "bib/app/SortableTable.hpp"
#include "bib/app/StringConversion.hpp"

namespace bib::app {
    namespace {
        using Column = MemberTableModel::Column;

        Details::Loan loanOf(const LibraryService& service, const Book& book) {
            Details::Loan loan{.title = toQString(book.title()), .id = toQString(formatBookId(book.id())), .since = {}};
            if (const auto lent = service.lendDate(book.id()); lent.ok() && *lent.value()) {
                loan.since = "seit " + dateText(**lent.value());
            }
            return loan;
        }
    }

    MemberView::MemberView(LibraryService& service, QWidget* parent)
        : RecordView({.title = "Ausleihende",
                      .addButton = "Neue Person",
                      .searchHint = "Name, Ausweis-Nr. oder E-Mail …"},
                     parent),
          service_(service),
          model_(new MemberTableModel(this)) {
        QHeaderView& header = *createTable(model_).horizontalHeader();
        header.setSectionResizeMode(static_cast<int>(Column::Name), QHeaderView::Stretch);
        header.setSectionResizeMode(static_cast<int>(Column::Email), QHeaderView::Stretch);
        refresh();
    }

    void MemberView::onAdd() {
        MemberDialog dialog(service_, this);
        // Nach einem Fehler öffnet sich derselbe Dialog wieder, damit die Eingabe nicht verloren geht.
        while (dialog.exec() == QDialog::Accepted) {
            const auto added = service_.addMember(dialog.input());
            if (added.ok()) {
                finishChange(added.value()->id());
                return;
            }
            showFailure(this, "Neue Person", added);
        }
    }

    void MemberView::onEdit() {
        const std::optional<int> row = selectedRow();
        if (!row) {
            return;
        }
        const Member member = model_->itemAt(*row);
        MemberDialog dialog(service_, member, this);
        while (dialog.exec() == QDialog::Accepted) {
            const auto updated = service_.updateMember(member.id(), dialog.input());
            if (updated.ok()) {
                finishChange(member.id());
                return;
            }
            showFailure(this, "Person bearbeiten", updated);
        }
    }

    void MemberView::onDelete() {
        const std::optional<int> row = selectedRow();
        if (!row) {
            return;
        }
        const Member member = model_->itemAt(*row);
        const QString explanation = fullName(member) + " (" + toQString(formatMemberId(member.id()))
                                    + ") wird dauerhaft aus daten/ausleihende.dat entfernt. "
                                      "Das lässt sich nicht rückgängig machen.";
        if (!confirmDeletion(this, "Person wirklich löschen?", explanation)) {
            return;
        }
        const auto deleted = service_.deleteMember(member.id());
        if (!deleted.ok()) {
            showFailure(this, "Löschen", deleted);
            return;
        }
        finishChange(std::nullopt);
    }

    void MemberView::loadItems(const std::string& query) {
        const auto found = service_.searchMembers(query);
        if (!found.ok()) {
            showFailure(this, "Suche", found);
            return;
        }
        model_->setItems(*found.value());
    }

    std::uint32_t MemberView::idAt(int row) const {
        return model_->itemAt(row).id();
    }

    Details MemberView::detailsAt(int row) const {
        const Member& member = model_->itemAt(row);
        Details details{
            .title = fullName(member),
            .subtitle = {},
            .rows = {{"Vorname", toQString(member.firstName())},
                     {"Nachname", toQString(member.lastName())},
                     {"Ausweis-Nr.", toQString(formatMemberId(member.id()))},
                     {.label = "E-Mail", .value = toQString(member.email()), .wide = true}},
            .notice = {},
            .listTitle = {},
            .list = {},
        };
        if (const auto loans = service_.loansOfMember(member.id()); loans.ok()) {
            for (const Book& book : *loans.value()) {
                details.list.push_back(loanOf(service_, book));
            }
            details.listTitle = QString("Ausgeliehene Bücher (%1)").arg(details.list.size());
        }
        return details;
    }
}
