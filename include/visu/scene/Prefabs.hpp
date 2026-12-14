#pragma once

#include <string>
#include "visu/scene/SpawnParams.hpp"

namespace ee::scene {
    class WorldRegistry;
} // namespace ee::scene
namespace ee::ecs {
    class World;

} // namespace ee::ecs

namespace ee::core {
    struct PrefabRef;
}

namespace ee::prefab {

    void setRegistry(const ee::scene::WorldRegistry* _reg);

    ee::ecs::EntityID spawn(ee::ecs::World& _w, ee::core::PrefabRef& _ref, const ee::scene::SpawnParams& _p = {});
    ee::ecs::EntityID spawn(ee::ecs::World& _w, const std::string& _path, const ee::scene::SpawnParams& _p = {});

} // namespace ee::prefab