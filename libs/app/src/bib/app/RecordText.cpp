#include "bib/app/RecordText.hpp"

#include "bib/Book.hpp"
#include "bib/IdFormat.hpp"
#include "bib/LibraryService.hpp"
#include "bib/Member.hpp"
#include "bib/app/DateText.hpp"
#include "bib/app/StringConversion.hpp"

namespace bib::app {
    QString statusText(BookStatus status) {
        return status == BookStatus::Available ? QStringLiteral("Verfügbar") : QStringLiteral("Ausgeliehen");
    }

    QString fullName(const Member& member) {
        return toQString(member.firstName() + ' ' + member.lastName());
    }

    QString borrowerText(const LibraryService& service, const Book& book) {
        if (book.isAvailable()) {
            return {};
        }
        QString text;
        if (const auto borrower = service.findMember(book.borrowerId()); borrower.ok()) {
            const Member& member = *borrower.value();
            text = "Ausgeliehen an " + fullName(member) + " (" + toQString(formatMemberId(member.id())) + ")";
        }
        if (const auto lent = service.lendDate(book.id()); lent.ok() && *lent.value()) {
            text += "\nseit " + dateText(**lent.value());
        }
        return text;
    }
}
