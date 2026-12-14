#pragma once

#include <cstdint>
#include "math/Vector.hpp"
#include "visu/core/EntityRef.hpp"

namespace ee::ecs {
    using EntityID = uint32_t;
}
namespace ee::scene {

    struct SpawnParams {
        ee::math::Vector<3, float> position{};
        ee::math::Vector<3, float> euler{};
        ee::ecs::EntityID parent = ee::core::EntityRef::kNone;
    };
} // namespace ee::scene