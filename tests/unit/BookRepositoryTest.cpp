#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "bib/Book.hpp"
#include "bib/BookRepository.hpp"
#include "bib/BookStatus.hpp"
#include "bib/Id.hpp"

namespace {
    // Legt ein Buch mit der nächsten freien ID an.
    void addBook(bib::BookRepository& repository, std::string title,
                 std::string author = "Michael Ende", std::string isbn = "9783161484100") {
        repository.add(bib::Book(repository.nextId(), std::move(isbn), std::move(title), std::move(author), 1973));
    }

    // Drei Bücher mit den IDs 1, 2 und 3.
    bib::BookRepository makeRepositoryWithThreeBooks() {
        bib::BookRepository repository;
        addBook(repository, "Momo");
        addBook(repository, "Emil");
        addBook(repository, "Krabat");
        return repository;
    }

    void lendBook(bib::BookRepository& repository, std::uint32_t bookId, std::uint32_t memberId) {
        bib::Book book = *repository.findById(bookId);
        book.lendTo(memberId);
        repository.update(book);
    }

    // Nur die IDs, damit sich ein Suchergebnis in einer Zeile vergleichen lässt.
    std::vector<std::uint32_t> idsOf(const std::vector<bib::Book>& books) {
        std::vector<std::uint32_t> ids;
        for (const bib::Book& book : books) {
            ids.push_back(book.id());
        }
        return ids;
    }

    using Ids = std::vector<std::uint32_t>;
}

TEST(BookRepositoryTest, StartsEmptyWithFirstIdOne) {
    const bib::BookRepository repository;

    EXPECT_TRUE(repository.books().empty());
    EXPECT_EQ(repository.nextId(), 1u);
}

TEST(BookRepositoryTest, KeepsAddedBooksSortedById) {
    // Arrange
    bib::BookRepository repository;

    // Act
    repository.add(bib::Book(repository.nextId(), "9783161484100", "Momo", "Michael Ende", 1973));
    repository.add(bib::Book(repository.nextId(), "9783161484100", "Emil", "Erich Kästner", 1929));
    repository.add(bib::Book(repository.nextId(), "9783161484100", "Krabat", "Otfried Preußler", 1971));

    // Assert
    const auto& books = repository.books();
    ASSERT_EQ(books.size(), 3u);
    EXPECT_EQ(books[0].id(), 1u);
    EXPECT_EQ(books[0].title(), "Momo");
    EXPECT_EQ(books[1].id(), 2u);
    EXPECT_EQ(books[1].title(), "Emil");
    EXPECT_EQ(books[2].id(), 3u);
    EXPECT_EQ(books[2].title(), "Krabat");
    EXPECT_EQ(repository.nextId(), 4u);
}

TEST(BookRepositoryTest, FindsFirstMiddleAndLastBookById) {
    const bib::BookRepository repository = makeRepositoryWithThreeBooks();

    const bib::Book* first = repository.findById(1);
    const bib::Book* middle = repository.findById(2);
    const bib::Book* last = repository.findById(3);

    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->title(), "Momo");
    ASSERT_NE(middle, nullptr);
    EXPECT_EQ(middle->title(), "Emil");
    ASSERT_NE(last, nullptr);
    EXPECT_EQ(last->title(), "Krabat");
}

TEST(BookRepositoryTest, FindsNothingForUnknownId) {
    const bib::BookRepository repository = makeRepositoryWithThreeBooks();

    EXPECT_EQ(repository.findById(0), nullptr);
    EXPECT_EQ(repository.findById(4), nullptr);
}

TEST(BookRepositoryTest, FindsNothingInEmptyRepository) {
    const bib::BookRepository repository;

    EXPECT_EQ(repository.findById(1), nullptr);
}

TEST(BookRepositoryTest, UpdatesOnlyTheGivenBook) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();
    bib::Book changed = *repository.findById(2);
    changed.edit("9783161484100", "Pünktchen und Anton", "Erich Kästner", 1931);

    const bool updated = repository.update(changed);

    EXPECT_TRUE(updated);
    ASSERT_EQ(repository.books().size(), 3u);
    EXPECT_EQ(repository.books()[0].title(), "Momo");
    EXPECT_EQ(repository.books()[1].id(), 2u);
    EXPECT_EQ(repository.books()[1].title(), "Pünktchen und Anton");
    EXPECT_EQ(repository.books()[2].title(), "Krabat");
}

TEST(BookRepositoryTest, UpdateRejectsUnknownBook) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();

    const bool updated = repository.update(bib::Book(99, "9783161484100", "Emil", "Erich Kästner", 1929));

    EXPECT_FALSE(updated);
    EXPECT_EQ(repository.books().size(), 3u);
    EXPECT_EQ(repository.findById(99), nullptr);
}

TEST(BookRepositoryTest, RemovesOnlyTheGivenBook) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();

    const bool removed = repository.remove(2);

    EXPECT_TRUE(removed);
    EXPECT_EQ(repository.books().size(), 2u);
    EXPECT_NE(repository.findById(1), nullptr);
    EXPECT_EQ(repository.findById(2), nullptr);
    EXPECT_NE(repository.findById(3), nullptr);
}

TEST(BookRepositoryTest, RemoveRejectsUnknownId) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();

    EXPECT_FALSE(repository.remove(99));
    EXPECT_EQ(repository.books().size(), 3u);
}

TEST(BookRepositoryTest, DoesNotReuseRemovedId) {
    // Die höchste ID löschen: Nur hier fiele auf, wenn die neue ID aus dem letzten Buch berechnet würde.
    bib::BookRepository repository = makeRepositoryWithThreeBooks();
    repository.remove(3);

    addBook(repository, "Jim Knopf");

    EXPECT_EQ(repository.findById(3), nullptr);
    const bib::Book* added = repository.findById(4);
    ASSERT_NE(added, nullptr);
    EXPECT_EQ(added->title(), "Jim Knopf");
}

TEST(BookRepositoryTest, SearchIgnoresCase) {
    bib::BookRepository repository;
    addBook(repository, "Der Hobbit", "J. R. R. Tolkien");
    addBook(repository, "Momo");

    EXPECT_EQ(idsOf(repository.search("tolk", std::nullopt)), Ids{1});
    EXPECT_EQ(idsOf(repository.search("TOLK", std::nullopt)), Ids{1});
}

TEST(BookRepositoryTest, SearchIgnoresCaseOfUmlauts) {
    bib::BookRepository repository;
    addBook(repository, "ÄPFEL");
    addBook(repository, "Birnen");

    EXPECT_EQ(idsOf(repository.search("äpfel", std::nullopt)), Ids{1});
}

TEST(BookRepositoryTest, SearchTreatsEszettLikeDoubleS) {
    bib::BookRepository repository;
    addBook(repository, "Die Straße");
    addBook(repository, "Der Weg");

    EXPECT_EQ(idsOf(repository.search("strasse", std::nullopt)), Ids{1});
}

TEST(BookRepositoryTest, SearchFindsBookByEveryField) {
    bib::BookRepository repository;
    addBook(repository, "Momo", "Michael Ende", "9783161484100");
    addBook(repository, "Krabat", "Otfried Preußler", "9780306406157");

    EXPECT_EQ(idsOf(repository.search("raba", std::nullopt)), Ids{2});
    EXPECT_EQ(idsOf(repository.search("otfried", std::nullopt)), Ids{2});
    EXPECT_EQ(idsOf(repository.search("030640", std::nullopt)), Ids{2});
    EXPECT_EQ(idsOf(repository.search("B-00002", std::nullopt)), Ids{2});
    EXPECT_EQ(idsOf(repository.search("b-2", std::nullopt)), Ids{2});
}

TEST(BookRepositoryTest, SearchFindsNumberAsIdAndInIsbn) {
    bib::BookRepository repository;
    addBook(repository, "Treffer über die ISBN", "Michael Ende", "9781042000006");
    while (repository.nextId() <= 1043) {
        addBook(repository, "Momo");
    }

    EXPECT_EQ(idsOf(repository.search("1042", std::nullopt)), (Ids{1, 1042}));
}

TEST(BookRepositoryTest, SearchIgnoresHyphensInIsbn) {
    bib::BookRepository repository;
    addBook(repository, "Momo", "Michael Ende", "9783161484100");
    addBook(repository, "Krabat", "Otfried Preußler", "0306406152");

    EXPECT_EQ(idsOf(repository.search("978-3", std::nullopt)), Ids{1});
}

TEST(BookRepositoryTest, SearchForHyphenFindsOnlyTextWithHyphen) {
    // Ohne Bindestriche bliebe für den ISBN-Vergleich ein leerer Text übrig, der überall passt.
    bib::BookRepository repository;
    addBook(repository, "Momo");
    addBook(repository, "Spider-Man");

    EXPECT_EQ(idsOf(repository.search("-", std::nullopt)), Ids{2});
}

TEST(BookRepositoryTest, SearchIgnoresSpacesAroundQuery) {
    const bib::BookRepository repository = makeRepositoryWithThreeBooks();

    EXPECT_EQ(idsOf(repository.search("  momo ", std::nullopt)), Ids{1});
}

TEST(BookRepositoryTest, SearchFindsNothingForUnknownText) {
    const bib::BookRepository repository = makeRepositoryWithThreeBooks();

    EXPECT_TRUE(repository.search("Faust", std::nullopt).empty());
}

TEST(BookRepositoryTest, EmptySearchFindsAllBooks) {
    const bib::BookRepository repository = makeRepositoryWithThreeBooks();

    EXPECT_EQ(idsOf(repository.search("", std::nullopt)), (Ids{1, 2, 3}));
}

TEST(BookRepositoryTest, EmptySearchWithStatusFindsOnlyBooksWithThatStatus) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();
    lendBook(repository, 2, 42);

    EXPECT_EQ(idsOf(repository.search("", bib::BookStatus::Lent)), Ids{2});
    EXPECT_EQ(idsOf(repository.search("", bib::BookStatus::Available)), (Ids{1, 3}));
    EXPECT_EQ(idsOf(repository.search("", std::nullopt)), (Ids{1, 2, 3}));
}

TEST(BookRepositoryTest, SearchCombinesTextAndStatus) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();
    lendBook(repository, 2, 42);

    EXPECT_EQ(idsOf(repository.search("emil", bib::BookStatus::Lent)), Ids{2});
    EXPECT_TRUE(repository.search("emil", bib::BookStatus::Available).empty());
    EXPECT_TRUE(repository.search("B-00002", bib::BookStatus::Available).empty());
}

TEST(BookRepositoryTest, FindsExactlyTheBooksOfABorrower) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();
    lendBook(repository, 1, 42);
    lendBook(repository, 2, 7);
    lendBook(repository, 3, 42);

    EXPECT_EQ(idsOf(repository.findByBorrower(42)), (Ids{1, 3}));
}

TEST(BookRepositoryTest, FindsNoBooksForMemberWithoutLoans) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();
    lendBook(repository, 1, 42);

    EXPECT_TRUE(repository.findByBorrower(7).empty());
}

TEST(BookRepositoryTest, FindsNoBooksForMissingMemberId) {
    // noId steht bei verfügbaren Büchern in borrowerId, sie gehören trotzdem niemandem.
    const bib::BookRepository repository = makeRepositoryWithThreeBooks();

    EXPECT_TRUE(repository.findByBorrower(bib::noId).empty());
}

TEST(BookRepositoryTest, TakesBackLastAddIncludingId) {
    bib::BookRepository repository = makeRepositoryWithThreeBooks();

    repository.undoAdd();

    EXPECT_EQ(idsOf(repository.books()), (Ids{1, 2}));
    EXPECT_EQ(repository.nextId(), 3u);
}

TEST(BookRepositoryTest, RestoresRemovedBookAtItsOldPosition) {
    for (const std::uint32_t id : {1u, 2u, 3u}) {
        bib::BookRepository repository = makeRepositoryWithThreeBooks();
        const bib::Book removed = *repository.findById(id);
        repository.remove(id);

        repository.restore(removed);

        EXPECT_EQ(idsOf(repository.books()), (Ids{1, 2, 3}));
        EXPECT_EQ(repository.nextId(), 4u);
    }
}
