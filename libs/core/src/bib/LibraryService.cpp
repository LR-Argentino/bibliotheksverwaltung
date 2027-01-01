#include "bib/LibraryService.hpp"

#include <cstddef>
#include <string>
#include <utility>

#include "bib/ErrorCode.hpp"
#include "bib/LibraryData.hpp"
#include "bib/Messages.hpp"

namespace bib {
    namespace {
        // Gibt den Fehler eines Zwischenschritts als Ergebnis des Anwendungsfalls weiter.
        template <typename T, typename U>
        Result<T> failureOf(const Result<U>& step) {
            return Result<T>::failure(step.code(), step.message(), step.fieldErrors());
        }

        // Nur für geprüfte Eingaben: Der Validator lässt nur Jahre zu, die in 16 Bit passen.
        std::uint16_t toYear(const std::string& text) {
            return static_cast<std::uint16_t>(std::stoi(text));
        }
    }

    LibraryService::LibraryService(IStorage& storage, Clock clock)
        : storage_(storage),
          validator_(std::move(clock)) {}

    Result<std::monostate> LibraryService::load() {
        const Result<LibraryData> loaded = storage_.loadAll();
        if (!loaded.ok()) {
            return failureOf<std::monostate>(loaded);
        }

        books_ = BookRepository(loaded.value()->books);
        members_ = MemberRepository(loaded.value()->members);
        transactions_ = TransactionRepository(loaded.value()->transactions);
        return Result<std::monostate>::success({});
    }

    Result<Book> LibraryService::addBook(const BookInput& input) {
        const Result<BookInput> validated = validator_.validateBook(input);
        if (!validated.ok()) {
            return failureOf<Book>(validated);
        }

        const BookInput& cleaned = *validated.value();
        const Book book(books_.nextId(), cleaned.isbn, cleaned.title, cleaned.author, toYear(cleaned.year));
        books_.add(book);
        return saveBooks(book);
    }

    Result<Book> LibraryService::updateBook(std::uint32_t id, const BookInput& input) {
        const Result<BookInput> validated = validator_.validateBook(input);
        if (!validated.ok()) {
            return failureOf<Book>(validated);
        }
        const Book* const current = books_.findById(id);
        if (current == nullptr) {
            return Result<Book>::failure(ErrorCode::NotFound, bookNotFoundMessage(id));
        }

        const BookInput& cleaned = *validated.value();
        Book edited = *current;
        edited.edit(cleaned.isbn, cleaned.title, cleaned.author, toYear(cleaned.year));
        books_.update(edited);
        return saveBooks(edited);
    }

    Result<Book> LibraryService::deleteBook(std::uint32_t id) {
        const Book* const current = books_.findById(id);
        if (current == nullptr) {
            return Result<Book>::failure(ErrorCode::NotFound, bookNotFoundMessage(id));
        }
        if (!current->isAvailable()) {
            return Result<Book>::failure(ErrorCode::BookNotAvailable, lentBookDeletionMessage(current->title()));
        }

        // Vor dem Löschen kopieren, danach ist der Zeiger ungültig.
        const Book deleted = *current;
        books_.remove(id);
        return saveBooks(deleted);
    }

    Result<Member> LibraryService::addMember(const MemberInput& input) {
        const Result<MemberInput> validated = validator_.validateMember(input);
        if (!validated.ok()) {
            return failureOf<Member>(validated);
        }

        const MemberInput& cleaned = *validated.value();
        const Member member(members_.nextId(), cleaned.firstName, cleaned.lastName, cleaned.email);
        members_.add(member);
        return saveMembers(member);
    }

    Result<Member> LibraryService::updateMember(std::uint32_t id, const MemberInput& input) {
        const Result<MemberInput> validated = validator_.validateMember(input);
        if (!validated.ok()) {
            return failureOf<Member>(validated);
        }
        const Member* const current = members_.findById(id);
        if (current == nullptr) {
            return Result<Member>::failure(ErrorCode::NotFound, memberNotFoundMessage(id));
        }

        const MemberInput& cleaned = *validated.value();
        Member edited = *current;
        edited.edit(cleaned.firstName, cleaned.lastName, cleaned.email);
        members_.update(edited);
        return saveMembers(edited);
    }

    Result<Member> LibraryService::deleteMember(std::uint32_t id) {
        const Member* const current = members_.findById(id);
        if (current == nullptr) {
            return Result<Member>::failure(ErrorCode::NotFound, memberNotFoundMessage(id));
        }
        const std::size_t lentBooks = books_.findByBorrower(id).size();
        if (lentBooks > 0) {
            const std::string name = current->firstName() + ' ' + current->lastName();
            return Result<Member>::failure(ErrorCode::HasOpenLoans, openLoansMessage(name, id, lentBooks));
        }

        // Vor dem Löschen kopieren, danach ist der Zeiger ungültig.
        const Member deleted = *current;
        members_.remove(id);
        return saveMembers(deleted);
    }

    Result<Book> LibraryService::saveBooks(Book affected) {
        const auto saved = storage_.saveBooks(books_.books(), books_.nextId());
        if (!saved.ok()) {
            return failureOf<Book>(saved);
        }
        return Result<Book>::success(std::move(affected));
    }

    Result<Member> LibraryService::saveMembers(Member affected) {
        const auto saved = storage_.saveMembers(members_.members(), members_.nextId());
        if (!saved.ok()) {
            return failureOf<Member>(saved);
        }
        return Result<Member>::success(std::move(affected));
    }
}
