#include "bib/MemberRepository.hpp"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <utility>

#include "bib/IdFormat.hpp"
#include "bib/InputCleaning.hpp"
#include "bib/SearchForm.hpp"

namespace bib {
    namespace {
        // Der Suchbegriff in allen Formen, die verglichen werden. Einmal je Suche berechnet, nicht je Person.
        struct MemberQuery {
            std::string text;
            std::optional<std::uint32_t> id;
        };

        MemberQuery makeMemberQuery(std::string_view query) {
            return MemberQuery{
                .text = toSearchForm(cleanText(query)),
                .id = parseMemberId(query).value(),
            };
        }

        bool matches(const Member& member, const MemberQuery& query) {
            return member.searchKey().find(query.text) != std::string::npos
                || query.id == member.id();
        }
    }

    MemberRepository::MemberRepository(StoredList<Member> stored)
        : members_(std::move(stored.items)),
          nextId_(stored.nextId) {}

    const std::vector<Member>& MemberRepository::members() const {
        return members_;
    }

    std::uint32_t MemberRepository::nextId() const {
        return nextId_;
    }

    void MemberRepository::add(Member member) {
        const std::uint32_t id = member.id();
        members_.push_back(std::move(member));
        nextId_ = id + 1;
    }

    bool MemberRepository::update(Member member) {
        const auto position = positionOf(member.id());
        if (position == members_.end()) {
            return false;
        }

        // positionOf erlaubt nur Lesen, zum Ändern führt der Weg über den Index.
        const auto index = static_cast<std::size_t>(position - members_.begin());
        members_[index] = std::move(member);
        return true;
    }

    bool MemberRepository::remove(std::uint32_t id) {
        const auto position = positionOf(id);
        if (position == members_.end()) {
            return false;
        }

        members_.erase(position);
        return true;
    }

    void MemberRepository::undoAdd() {
        nextId_ = members_.back().id();
        members_.pop_back();
    }

    void MemberRepository::restore(Member member) {
        const auto position = std::lower_bound(
            members_.begin(), members_.end(), member.id(),
            [](const Member& other, std::uint32_t id) { return other.id() < id; });
        members_.insert(position, std::move(member));
    }

    const Member* MemberRepository::findById(std::uint32_t id) const {
        const auto position = positionOf(id);
        return position == members_.end() ? nullptr : &*position;
    }

    std::vector<Member> MemberRepository::search(std::string_view query) const {
        const MemberQuery memberQuery = makeMemberQuery(query);

        std::vector<Member> found;
        for (const Member& member : members_) {
            if (matches(member, memberQuery)) {
                found.push_back(member);
            }
        }
        return found;
    }

    std::vector<Member>::const_iterator MemberRepository::positionOf(std::uint32_t id) const {
        const auto position = std::lower_bound(
            members_.begin(), members_.end(), id,
            [](const Member& member, std::uint32_t searchedId) { return member.id() < searchedId; });

        // lower_bound liefert die erste Person mit mindestens dieser ID, das kann auch eine andere sein.
        if (position == members_.end() || position->id() != id) {
            return members_.end();
        }
        return position;
    }
}
