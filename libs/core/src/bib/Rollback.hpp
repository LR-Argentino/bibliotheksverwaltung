#ifndef BIBLIOTHEKSVERWALTUNG_ROLLBACK_HPP
#define BIBLIOTHEKSVERWALTUNG_ROLLBACK_HPP

#include <concepts>
#include <utility>

namespace bib {
    // Nimmt eine Änderung beim Verlassen des Blocks zurück, auch bei einer Ausnahme.
    // Nach dem Aufruf von keepChanges() bleibt die Änderung bestehen.
    template <std::invocable Undo>
    class Rollback {
    public:
        explicit Rollback(Undo undo) : undo_(std::move(undo)) {}

        Rollback(const Rollback&) = delete;
        Rollback& operator=(const Rollback&) = delete;

        ~Rollback() {
            if (!active_) {
                return;
            }
            try {
                undo_();
            } catch (...) {
                // Ein Destruktor darf keine Ausnahme weitergeben (C.36), sonst endet das Programm.
            }
        }

        void keepChanges() noexcept { active_ = false; }

    private:
        Undo undo_;
        bool active_ = true;
    };
}

#endif //BIBLIOTHEKSVERWALTUNG_ROLLBACK_HPP
