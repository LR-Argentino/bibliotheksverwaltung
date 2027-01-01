#include "bib/LibraryService.hpp"

#include <cstddef>
#include <string>
#include <utility>

#include "bib/ErrorCode.hpp"
#include "bib/LibraryData.hpp"
#include "bib/LocalTime.hpp"
#include "bib/Messages.hpp"
#include "bib/ReportService.hpp"
#include "bib/Rollback.hpp"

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

        std::string fullName(const Member& member) {
            return member.firstName() + ' ' + member.lastName();
        }

        template <typename T>
        Result<T> bookNotFound(std::uint32_t id) {
            return Result<T>::failure(ErrorCode::NotFound, bookNotFoundMessage(id));
        }

        template <typename T>
        Result<T> memberNotFound(std::uint32_t id) {
            return Result<T>::failure(ErrorCode::NotFound, memberNotFoundMessage(id));
        }

        template <typename T>
        Result<T> internalError() {
            return Result<T>::failure(ErrorCode::InternalError, std::string(internalErrorMessage));
        }

        // Führt einen Anwendungsfall aus. Die einzige Stelle, an der Ausnahmen zu InternalError werden.
        template <typename T, typename UseCase>
        Result<T> guarded(UseCase useCase) {
            try {
                return useCase();
            } catch (...) {
                return internalError<T>();
            }
        }
    }

    LibraryService::LibraryService(IStorage& storage, Clock clock, const Logger* logger)
        : storage_(storage),
          clock_(std::move(clock)),
          logger_(logger),
          validator_(clock_) {}

    Result<std::monostate> LibraryService::load() {
        return guarded<std::monostate>([&] {
            const auto start = std::chrono::steady_clock::now();
            const Result<LibraryData> loaded = storage_.loadAll();
            if (!loaded.ok()) {
                log("Laden", 0, start);
                return failureOf<std::monostate>(loaded);
            }

            // Erst alles kopieren, dann übernehmen: Scheitert das Kopieren, bleibt der alte Bestand ganz.
            BookRepository books(loaded.value()->books);
            MemberRepository members(loaded.value()->members);
            TransactionRepository transactions(loaded.value()->transactions);
            books_ = std::move(books);
            members_ = std::move(members);
            transactions_ = std::move(transactions);
            lastSaved_ = loaded.value()->lastSaved;
            const std::size_t records =
                books_.books().size() + members_.members().size() + transactions_.transactions().size();
            log("Laden", records, start);
            return Result<std::monostate>::success({});
        });
    }

    Result<Book> LibraryService::addBook(const BookInput& input) {
        return guarded<Book>([&] {
            const Result<BookInput> validated = validator_.validateBook(input);
            if (!validated.ok()) {
                return failureOf<Book>(validated);
            }

            const BookInput& cleaned = *validated.value();
            Book book(books_.nextId(), cleaned.isbn, cleaned.title, cleaned.author, toYear(cleaned.year));
            books_.add(book);
            Rollback rollback([&] { books_.undoAdd(); });
            const auto saved = saveBooks();
            if (!saved.ok()) {
                return failureOf<Book>(saved);
            }
            rollback.keepChanges();
            return Result<Book>::success(std::move(book));
        });
    }

    Result<Book> LibraryService::updateBook(std::uint32_t id, const BookInput& input) {
        return guarded<Book>([&] {
            const Result<BookInput> validated = validator_.validateBook(input);
            if (!validated.ok()) {
                return failureOf<Book>(validated);
            }
            const Book* const current = books_.findById(id);
            if (current == nullptr) {
                return bookNotFound<Book>(id);
            }

            const BookInput& cleaned = *validated.value();
            Book before = *current;
            Book edited = before;
            edited.edit(cleaned.isbn, cleaned.title, cleaned.author, toYear(cleaned.year));
            books_.update(edited);
            Rollback rollback([&] { books_.update(std::move(before)); });
            const auto saved = saveBooks();
            if (!saved.ok()) {
                return failureOf<Book>(saved);
            }
            rollback.keepChanges();
            return Result<Book>::success(std::move(edited));
        });
    }

    Result<Book> LibraryService::deleteBook(std::uint32_t id) {
        return guarded<Book>([&] {
            const Book* const current = books_.findById(id);
            if (current == nullptr) {
                return bookNotFound<Book>(id);
            }
            if (!current->isAvailable()) {
                return Result<Book>::failure(ErrorCode::BookNotAvailable, lentBookDeletionMessage(current->title()));
            }

            // Vor dem Löschen kopieren, danach ist der Zeiger ungültig.
            Book deleted = *current;
            books_.remove(id);
            Rollback rollback([&] { books_.restore(std::move(deleted)); });
            const auto saved = saveBooks();
            if (!saved.ok()) {
                return failureOf<Book>(saved);
            }
            rollback.keepChanges();
            return Result<Book>::success(std::move(deleted));
        });
    }

    Result<Member> LibraryService::addMember(const MemberInput& input) {
        return guarded<Member>([&] {
            const Result<MemberInput> validated = validator_.validateMember(input);
            if (!validated.ok()) {
                return failureOf<Member>(validated);
            }

            const MemberInput& cleaned = *validated.value();
            Member member(members_.nextId(), cleaned.firstName, cleaned.lastName, cleaned.email);
            members_.add(member);
            Rollback rollback([&] { members_.undoAdd(); });
            const auto saved = saveMembers();
            if (!saved.ok()) {
                return failureOf<Member>(saved);
            }
            rollback.keepChanges();
            return Result<Member>::success(std::move(member));
        });
    }

    Result<Member> LibraryService::updateMember(std::uint32_t id, const MemberInput& input) {
        return guarded<Member>([&] {
            const Result<MemberInput> validated = validator_.validateMember(input);
            if (!validated.ok()) {
                return failureOf<Member>(validated);
            }
            const Member* const current = members_.findById(id);
            if (current == nullptr) {
                return memberNotFound<Member>(id);
            }

            const MemberInput& cleaned = *validated.value();
            Member before = *current;
            Member edited = before;
            edited.edit(cleaned.firstName, cleaned.lastName, cleaned.email);
            members_.update(edited);
            Rollback rollback([&] { members_.update(std::move(before)); });
            const auto saved = saveMembers();
            if (!saved.ok()) {
                return failureOf<Member>(saved);
            }
            rollback.keepChanges();
            return Result<Member>::success(std::move(edited));
        });
    }

    Result<Member> LibraryService::deleteMember(std::uint32_t id) {
        return guarded<Member>([&] {
            const Member* const current = members_.findById(id);
            if (current == nullptr) {
                return memberNotFound<Member>(id);
            }
            const std::size_t lentBooks = books_.findByBorrower(id).size();
            if (lentBooks > 0) {
                return Result<Member>::failure(ErrorCode::HasOpenLoans,
                                               openLoansMessage(fullName(*current), id, lentBooks));
            }

            // Vor dem Löschen kopieren, danach ist der Zeiger ungültig.
            Member deleted = *current;
            members_.remove(id);
            Rollback rollback([&] { members_.restore(std::move(deleted)); });
            const auto saved = saveMembers();
            if (!saved.ok()) {
                return failureOf<Member>(saved);
            }
            rollback.keepChanges();
            return Result<Member>::success(std::move(deleted));
        });
    }

    Result<Transaction> LibraryService::lendBook(std::uint32_t memberId, std::uint32_t bookId) {
        return guarded<Transaction>([&] {
            const Book* const book = books_.findById(bookId);
            if (book == nullptr) {
                return bookNotFound<Transaction>(bookId);
            }
            const Member* const member = members_.findById(memberId);
            if (member == nullptr) {
                return memberNotFound<Transaction>(memberId);
            }
            if (!book->isAvailable()) {
                const Member* const borrower = members_.findById(book->borrowerId());
                const auto lentSince = transactions_.lastLendOf(bookId);
                // Der Bestand widerspricht sich, z. B. fehlt der Ausleihvorgang nach einem Absturz.
                if (borrower == nullptr || !lentSince) {
                    return internalError<Transaction>();
                }
                return Result<Transaction>::failure(
                    ErrorCode::BookNotAvailable,
                    bookAlreadyLentMessage(book->title(), bookId, fullName(*borrower), borrower->id(),
                                           localDate(*lentSince)));
            }

            Book lent = *book;
            lent.lendTo(memberId);
            return recordTransaction(TransactionType::Lend, std::move(lent), *member);
        });
    }

    Result<Transaction> LibraryService::returnBook(std::uint32_t bookId) {
        return guarded<Transaction>([&] {
            const Book* const book = books_.findById(bookId);
            if (book == nullptr) {
                return bookNotFound<Transaction>(bookId);
            }
            if (book->isAvailable()) {
                return Result<Transaction>::failure(ErrorCode::BookNotLent, bookNotLentMessage(book->title()));
            }
            const Member* const borrower = members_.findById(book->borrowerId());
            if (borrower == nullptr) {
                return internalError<Transaction>();
            }

            Book returned = *book;
            returned.markReturned();
            return recordTransaction(TransactionType::Return, std::move(returned), *borrower);
        });
    }

    Result<std::vector<Book>> LibraryService::searchBooks(std::string_view query,
                                                          std::optional<BookStatus> status) const {
        return guarded<std::vector<Book>>([&] {
            const auto start = std::chrono::steady_clock::now();
            const Result<std::string> validated = Validator::validateSearchTerm(query);
            if (!validated.ok()) {
                return failureOf<std::vector<Book>>(validated);
            }

            std::vector<Book> found = books_.search(*validated.value(), status);
            log("Suche Bücher", found.size(), start);
            return Result<std::vector<Book>>::success(std::move(found));
        });
    }

    Result<std::vector<Member>> LibraryService::searchMembers(std::string_view query) const {
        return guarded<std::vector<Member>>([&] {
            const auto start = std::chrono::steady_clock::now();
            const Result<std::string> validated = Validator::validateSearchTerm(query);
            if (!validated.ok()) {
                return failureOf<std::vector<Member>>(validated);
            }

            std::vector<Member> found = members_.search(*validated.value());
            log("Suche Personen", found.size(), start);
            return Result<std::vector<Member>>::success(std::move(found));
        });
    }

    Result<Book> LibraryService::findBook(std::uint32_t id) const {
        return guarded<Book>([&] {
            const Book* const book = books_.findById(id);
            return book == nullptr ? bookNotFound<Book>(id) : Result<Book>::success(*book);
        });
    }

    Result<Member> LibraryService::findMember(std::uint32_t id) const {
        return guarded<Member>([&] {
            const Member* const member = members_.findById(id);
            return member == nullptr ? memberNotFound<Member>(id) : Result<Member>::success(*member);
        });
    }

    Result<BookInput> LibraryService::validateBook(const BookInput& input) const {
        return guarded<BookInput>([&] {
            return validator_.validateBook(input);
        });
    }

    Result<MemberInput> LibraryService::validateMember(const MemberInput& input) const {
        return guarded<MemberInput>([&] {
            return validator_.validateMember(input);
        });
    }

    Result<std::vector<Book>> LibraryService::loansOfMember(std::uint32_t memberId) const {
        return guarded<std::vector<Book>>([&] {
            if (members_.findById(memberId) == nullptr) {
                return memberNotFound<std::vector<Book>>(memberId);
            }
            return Result<std::vector<Book>>::success(books_.findByBorrower(memberId));
        });
    }

    Result<std::optional<std::chrono::sys_seconds>> LibraryService::lendDate(std::uint32_t bookId) const {
        return guarded<std::optional<std::chrono::sys_seconds>>([&] {
            using LendDate = std::optional<std::chrono::sys_seconds>;
            const Book* const book = books_.findById(bookId);
            if (book == nullptr) {
                return bookNotFound<LendDate>(bookId);
            }
            // Auch ein zurückgegebenes Buch hat eine letzte Ausleihe, sie ist aber beendet.
            return Result<LendDate>::success(book->isAvailable() ? std::nullopt : transactions_.lastLendOf(bookId));
        });
    }

    Result<DailyReport> LibraryService::dailyReport(std::chrono::year_month_day date) const {
        return guarded<DailyReport>([&] {
            const auto start = std::chrono::steady_clock::now();
            const auto validated = Validator::validateDate(date);
            if (!validated.ok()) {
                return failureOf<DailyReport>(validated);
            }

            DailyReport report = ReportService(transactions_).createDailyReport(date);
            log("Tagesbericht", report.transactions().size(), start);
            return Result<DailyReport>::success(std::move(report));
        });
    }

    Result<std::optional<std::chrono::sys_seconds>> LibraryService::lastSaved() const {
        return guarded<std::optional<std::chrono::sys_seconds>>([&] {
            return Result<std::optional<std::chrono::sys_seconds>>::success(lastSaved_);
        });
    }

    Result<std::monostate> LibraryService::saveBooks() {
        const auto start = std::chrono::steady_clock::now();
        const auto saved = storage_.saveBooks(books_.books(), books_.nextId());
        log("Speichern Bücher", books_.books().size(), start);
        if (!saved.ok()) {
            return failureOf<std::monostate>(saved);
        }
        lastSaved_ = saved.value();
        return Result<std::monostate>::success({});
    }

    Result<std::monostate> LibraryService::saveMembers() {
        const auto start = std::chrono::steady_clock::now();
        const auto saved = storage_.saveMembers(members_.members(), members_.nextId());
        log("Speichern Personen", members_.members().size(), start);
        if (!saved.ok()) {
            return failureOf<std::monostate>(saved);
        }
        lastSaved_ = saved.value();
        return Result<std::monostate>::success({});
    }

    Result<std::monostate> LibraryService::saveTransactions() {
        const auto start = std::chrono::steady_clock::now();
        const auto saved = storage_.saveTransactions(transactions_.transactions(), transactions_.nextId());
        log("Speichern Vorgänge", transactions_.transactions().size(), start);
        if (!saved.ok()) {
            return failureOf<std::monostate>(saved);
        }
        lastSaved_ = saved.value();
        return Result<std::monostate>::success({});
    }

    Result<Transaction> LibraryService::recordTransaction(TransactionType type, Book changed, const Member& member) {
        // Alles vorbereiten, was scheitern kann, bevor sich der Bestand ändert.
        Book before = *books_.findById(changed.id());
        const auto lastSavedBefore = lastSaved_;
        Transaction transaction{
            .id = transactions_.nextId(),
            .type = type,
            .bookId = changed.id(),
            .memberId = member.id(),
            .timestamp = clock_(),
            .bookTitle = changed.title(),
            .memberName = fullName(member),
        };

        bool booksWritten = false;
        transactions_.add(std::move(transaction));
        books_.update(std::move(changed));
        Rollback rollback([&] {
            transactions_.undoAdd();
            books_.update(std::move(before));
            lastSaved_ = lastSavedBefore;
            if (booksWritten) {
                // buecher.dat enthält schon die Änderung, deshalb mit dem alten Stand erneut schreiben (OE-3.1).
                storage_.saveBooks(books_.books(), books_.nextId());
            }
        });

        const auto booksSaved = saveBooks();
        if (!booksSaved.ok()) {
            return failureOf<Transaction>(booksSaved);
        }
        booksWritten = true;
        const auto transactionsSaved = saveTransactions();
        if (!transactionsSaved.ok()) {
            return failureOf<Transaction>(transactionsSaved);
        }
        rollback.keepChanges();
        return Result<Transaction>::success(transactions_.transactions().back());
    }

    void LibraryService::log(std::string_view operation, std::size_t hits,
                             std::chrono::steady_clock::time_point start) const {
        if (logger_ != nullptr) {
            logger_->log(operation, hits, std::chrono::steady_clock::now() - start);
        }
    }
}
