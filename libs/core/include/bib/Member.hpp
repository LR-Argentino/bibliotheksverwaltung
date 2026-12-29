#ifndef BIBLIOTHEKSVERWALTUNG_MEMBER_HPP
#define BIBLIOTHEKSVERWALTUNG_MEMBER_HPP

#include <cstdint>
#include <string>

namespace bib {
    class Member {
    public:
        Member(uint32_t id, std::string firstName, std::string lastName, std::string email);

        uint32_t id() const;
        const std::string& firstName() const;
        const std::string& lastName() const;
        const std::string& email() const;
        const std::string& searchKey() const;

        void edit(std::string firstName, std::string lastName, std::string email);

    private:
        uint32_t id_;
        std::string firstName_;
        std::string lastName_;
        std::string email_;
        std::string searchKey_;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_MEMBER_HPP
