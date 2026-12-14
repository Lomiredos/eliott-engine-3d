#pragma once

#include <cstdint>

namespace ee::core {
    struct EntityRef
    {
        static constexpr uint32_t kNone = 0xFFFFFFFFu;

        uint32_t id = kNone;

        bool valid() const { return id != kNone; }
        explicit operator bool() const { return valid(); }
    };

    // Variante typee : l'editeur refuse les entites sans le composant C.
    template <typename C>
    struct EntityRefOf : EntityRef
    {
    };
} // namespace ee::core
