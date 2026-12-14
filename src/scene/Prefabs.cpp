#include "visu/scene/Prefabs.hpp"

#include "visu/core/EntityRef.hpp"
#include "visu/core/PrefabStore.hpp"
#include "visu/scene/SpawnParams.hpp"
#include "visu/core/PrefabRef.hpp"
#include "ecs/World.hpp"
#include "visu/scene/WorldLoader.hpp"

#include <cstdio>
#include <memory>
#include <vector>

namespace {
    const ee::scene::WorldRegistry* g_reg = nullptr;
    constexpr ee::ecs::EntityID kNone = ee::core::EntityRef::kNone;
} // namespace

namespace ee::prefab {

    void setRegistry(const ee::scene::WorldRegistry* _reg) { g_reg = _reg; }

    ee::ecs::EntityID spawn(ee::ecs::World& _w, ee::core::PrefabRef& _ref, const ee::scene::SpawnParams& _p) {

        if (_ref.valid() == false) return kNone;

        if (_ref.cached.get() == nullptr) {
            _ref.cached = ee::core::getPrefab(_ref.path);
        }
        if (_ref.cached.get() == nullptr) return kNone;

        if (g_reg == nullptr) {
            std::fprintf(stderr, "[prefab] WorldRegistry not set !\n");
            return kNone;
        }

        ee::ecs::EntityID parent = kNone;
        std::vector<ee::ecs::EntityID> ids = ee::scene::instantiatePrefab(_w, _ref.cached->data, *g_reg, parent, _p);

        return parent == kNone ? ids.empty() ? kNone : ids[0] : parent;
    }

    ee::ecs::EntityID spawn(ee::ecs::World& _w, const std::string& _path, const ee::scene::SpawnParams& _p) {

        if (_path.empty()) return kNone;

        ee::core::PrefabRef ref;
        ref.path = _path;
        ref.cached = ee::core::getPrefab(_path);

        return spawn(_w, ref, _p);
    }
} // namespace ee::prefab