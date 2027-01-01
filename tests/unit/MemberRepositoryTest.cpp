#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "bib/Member.hpp"
#include "bib/MemberRepository.hpp"

namespace {
    // Legt eine Person mit der nächsten freien ID an.
    void addMember(bib::MemberRepository& repository, std::string firstName, std::string lastName, std::string email) {
        repository.add(bib::Member(repository.nextId(), std::move(firstName), std::move(lastName), std::move(email)));
    }

    // Drei Personen mit den IDs 1, 2 und 3.
    bib::MemberRepository makeRepositoryWithThreeMembers() {
        bib::MemberRepository repository;
        addMember(repository, "Lena", "Hoffmann", "lena@example.org");
        addMember(repository, "Jörg", "Weiß", "joerg@example.org");
        addMember(repository, "Erika", "Mustermann", "erika@example.org");
        return repository;
    }

    // Nur die IDs, damit sich ein Suchergebnis in einer Zeile vergleichen lässt.
    std::vector<std::uint32_t> idsOf(const std::vector<bib::Member>& members) {
        std::vector<std::uint32_t> ids;
        for (const bib::Member& member : members) {
            ids.push_back(member.id());
        }
        return ids;
    }

    using Ids = std::vector<std::uint32_t>;
}

TEST(MemberRepositoryTest, StartsEmptyWithFirstIdOne) {
    const bib::MemberRepository repository;

    EXPECT_TRUE(repository.members().empty());
    EXPECT_EQ(repository.nextId(), 1u);
    EXPECT_EQ(repository.findById(1), nullptr);
}

TEST(MemberRepositoryTest, KeepsAddedMembersSortedById) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    const auto& members = repository.members();
    ASSERT_EQ(members.size(), 3u);
    EXPECT_EQ(members[0].id(), 1u);
    EXPECT_EQ(members[1].id(), 2u);
    EXPECT_EQ(members[2].id(), 3u);
    EXPECT_EQ(repository.nextId(), 4u);
}

TEST(MemberRepositoryTest, FindsFirstMiddleAndLastMemberById) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    const bib::Member* first = repository.findById(1);
    const bib::Member* middle = repository.findById(2);
    const bib::Member* last = repository.findById(3);

    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->firstName(), "Lena");
    ASSERT_NE(middle, nullptr);
    EXPECT_EQ(middle->firstName(), "Jörg");
    ASSERT_NE(last, nullptr);
    EXPECT_EQ(last->firstName(), "Erika");
}

TEST(MemberRepositoryTest, FindsNothingForUnknownId) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_EQ(repository.findById(0), nullptr);
    EXPECT_EQ(repository.findById(4), nullptr);
}

TEST(MemberRepositoryTest, UpdatesOnlyTheGivenMember) {
    bib::MemberRepository repository = makeRepositoryWithThreeMembers();
    bib::Member changed = *repository.findById(2);
    changed.edit("Jörg", "Schneider", "joerg@example.org");

    const bool updated = repository.update(changed);

    EXPECT_TRUE(updated);
    ASSERT_EQ(repository.members().size(), 3u);
    EXPECT_EQ(repository.members()[0].lastName(), "Hoffmann");
    EXPECT_EQ(repository.members()[2].lastName(), "Mustermann");
    const bib::Member* found = repository.findById(2);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->lastName(), "Schneider");
}

TEST(MemberRepositoryTest, UpdateRejectsUnknownMember) {
    bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    const bool updated = repository.update(bib::Member(99, "Max", "Muster", "max@example.org"));

    EXPECT_FALSE(updated);
    EXPECT_EQ(repository.members().size(), 3u);
    EXPECT_EQ(repository.findById(99), nullptr);
}

TEST(MemberRepositoryTest, RemovesOnlyTheGivenMember) {
    bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    const bool removed = repository.remove(2);

    EXPECT_TRUE(removed);
    EXPECT_EQ(repository.members().size(), 2u);
    EXPECT_NE(repository.findById(1), nullptr);
    EXPECT_EQ(repository.findById(2), nullptr);
    EXPECT_NE(repository.findById(3), nullptr);
}

TEST(MemberRepositoryTest, RemoveRejectsUnknownId) {
    bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_FALSE(repository.remove(99));
    EXPECT_EQ(repository.members().size(), 3u);
}

TEST(MemberRepositoryTest, DoesNotReuseRemovedId) {
    // Die höchste ID löschen: Nur hier fiele auf, wenn die neue ID aus der letzten Person berechnet würde.
    bib::MemberRepository repository = makeRepositoryWithThreeMembers();
    repository.remove(3);

    addMember(repository, "Max", "Muster", "max@example.org");

    EXPECT_EQ(repository.findById(3), nullptr);
    const bib::Member* added = repository.findById(4);
    ASSERT_NE(added, nullptr);
    EXPECT_EQ(added->firstName(), "Max");
}

TEST(MemberRepositoryTest, SearchFindsMemberByEveryField) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_EQ(idsOf(repository.search("len")), Ids{1});
    EXPECT_EQ(idsOf(repository.search("offma")), Ids{1});
    EXPECT_EQ(idsOf(repository.search("lena@")), Ids{1});
    EXPECT_EQ(idsOf(repository.search("A-0001")), Ids{1});
    EXPECT_EQ(idsOf(repository.search("a-1")), Ids{1});
    EXPECT_EQ(idsOf(repository.search("1")), Ids{1});
}

TEST(MemberRepositoryTest, SearchFindsMemberByFullName) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_EQ(idsOf(repository.search("Lena Hoffmann")), Ids{1});
    EXPECT_EQ(idsOf(repository.search("jörg wei")), Ids{2});
}

TEST(MemberRepositoryTest, SearchDoesNotMatchAcrossNameAndEmail) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_TRUE(repository.search("Hoffmann lena@example.org").empty());
    EXPECT_TRUE(repository.search("hoffmannlena").empty());
}

TEST(MemberRepositoryTest, SearchFindsAllMatchingMembersSortedById) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_EQ(idsOf(repository.search("example.org")), (Ids{1, 2, 3}));
}

TEST(MemberRepositoryTest, SearchFindsNumberAsIdAndInEmail) {
    bib::MemberRepository repository;
    addMember(repository, "Lena", "Hoffmann", "lena2@example.org");
    addMember(repository, "Jörg", "Weiß", "joerg@example.org");
    addMember(repository, "Erika", "Mustermann", "erika@example.org");

    EXPECT_EQ(idsOf(repository.search("2")), (Ids{1, 2}));
}

TEST(MemberRepositoryTest, SearchIgnoresCaseUmlautsAndEszett) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_EQ(idsOf(repository.search("HOFFMANN")), Ids{1});
    EXPECT_EQ(idsOf(repository.search("JÖRG")), Ids{2});
    EXPECT_EQ(idsOf(repository.search("weiss")), Ids{2});
}

TEST(MemberRepositoryTest, SearchIgnoresSpacesAroundQuery) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_EQ(idsOf(repository.search("  lena ")), Ids{1});
}

TEST(MemberRepositoryTest, SearchDoesNotTreatBookIdAsMemberId) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_TRUE(repository.search("B-00001").empty());
}

TEST(MemberRepositoryTest, SearchFindsNothingForUnknownText) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_TRUE(repository.search("Schneider").empty());
}

TEST(MemberRepositoryTest, EmptySearchFindsAllMembers) {
    const bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    EXPECT_EQ(idsOf(repository.search("")), (Ids{1, 2, 3}));
}

TEST(MemberRepositoryTest, SearchUsesChangedName) {
    bib::MemberRepository repository = makeRepositoryWithThreeMembers();
    bib::Member changed = *repository.findById(1);
    changed.edit("Lena", "Schneider", "lena@example.org");
    repository.update(changed);

    EXPECT_EQ(idsOf(repository.search("schneider")), Ids{1});
    EXPECT_TRUE(repository.search("hoffmann").empty());
}

TEST(MemberRepositoryTest, TakesBackLastAddIncludingId) {
    bib::MemberRepository repository = makeRepositoryWithThreeMembers();

    repository.undoAdd();

    EXPECT_EQ(idsOf(repository.members()), (Ids{1, 2}));
    EXPECT_EQ(repository.nextId(), 3u);
}

TEST(MemberRepositoryTest, RestoresRemovedMemberAtItsOldPosition) {
    for (const std::uint32_t id : {1u, 2u, 3u}) {
        bib::MemberRepository repository = makeRepositoryWithThreeMembers();
        const bib::Member removed = *repository.findById(id);
        repository.remove(id);

        repository.restore(removed);

        EXPECT_EQ(idsOf(repository.members()), (Ids{1, 2, 3}));
        EXPECT_EQ(repository.nextId(), 4u);
    }
}
