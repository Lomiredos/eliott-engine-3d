#pragma once

#include "ecs/ComponentArray.hpp"
#include "ecs/World.hpp"
#include "ecs/ComponentRegistry.hpp"

#include "math/Quaternion.hpp"
#include "math/Vector.hpp"
#include "visu/components/TransformComponent.hpp"
#include "visu/core/EntityRef.hpp"
#include "visu/core/SceneInfo.hpp"
#include "visu/reflect/Reflect.hpp"
#include "visu/reflect/SceneBind.hpp"

#include "visu/components/Components.hpp"

#include <algorithm>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

namespace ee::scene {
    class WorldRegistry {
    public:
        using Entities = std::vector<ee::ecs::EntityID>;

        struct Entry {
            std::function<void(ee::ecs::World&, ee::ecs::EntityID, const ComponentInstance&, const Entities&)> add;
            std::function<size_t()> componentId;
            std::function<bool(ee::ecs::World&, ee::ecs::EntityID)> has;
            std::function<ComponentInstance(ee::ecs::World&, ee::ecs::EntityID, const Entities&)> save;
            std::function<void(ee::ecs::World&, ee::ecs::EntityID, const ComponentInstance&, const Entities&)> patch;
        };

        template <typename T> void reg() {
            Entry e;
            e.add = [](ee::ecs::World& _w, ee::ecs::EntityID _id, const ComponentInstance& _ci, const Entities& _ents) {
                _w.addComponent<T>(_id, ee::reflection::loadFromInstance<T>(_ci, &_ents));
            };
            e.componentId = []() { return ee::ecs::getComponentID<T>(); };
            e.has = [](ee::ecs::World& _w, ee::ecs::EntityID _id) { return _w.hasComponent<T>(_id); };
            e.save = [](ee::ecs::World& _w, ee::ecs::EntityID _id, const Entities& _ents) {
                return ee::reflection::saveToInstance<T>(*_w.getComponent<T>(_id), &_ents);
            };
            e.patch = [](ee::ecs::World& _w, ee::ecs::EntityID _id, const ComponentInstance& _ci,
                         const Entities& _ents) {
                if (_w.hasComponent<T>(_id))
                    ee::reflection::patchFromInstance<T>(*_w.getComponent<T>(_id), _ci, &_ents);
            };

            std::string name = ee::reflection::Reflect<T>::name;
            if (m_entries.find(name) == m_entries.end()) m_order.push_back(name);
            m_entries[name] = std::move(e);
        }

        const std::vector<std::string>& names() const { return m_order; }

        const Entry* find(const std::string& _name) const {
            auto it = m_entries.find(_name);
            return it == m_entries.end() ? nullptr : &it->second;
        }

        ee::ecs::Signature signatureOf(const std::vector<std::string>& _names) const {
            ee::ecs::Signature sig;
            for (const std::string& n : _names)
                if (const Entry* e = find(n)) sig.set(e->componentId());
            return sig;
        }

    private:
        std::unordered_map<std::string, Entry> m_entries;
        std::vector<std::string> m_order;
    };

    inline void registerEngineComponents(WorldRegistry& _reg) {
        _reg.reg<TransformComponent>();
        _reg.reg<SphereComponent>();
        _reg.reg<RectComponent>();
        _reg.reg<CapsuleComponent>();
        _reg.reg<MeshComponent>();
        _reg.reg<RigidBodyComponent>();
        _reg.reg<ColliderComponent>();
        _reg.reg<CameraComponent>();
        _reg.reg<MaterialComponent>();
        _reg.reg<DirectionalLightComponent>();
        _reg.reg<PointLightComponent>();
        _reg.reg<AmbientLightComponent>();
        _reg.reg<StateMachineComponent>();
    }

    inline std::vector<ee::ecs::EntityID> spawnEntitys(ee::ecs::World& _world, const std::vector<EntityInfo>& _entities,
                                                       const WorldRegistry& _reg) {

        std::vector<ee::ecs::EntityID> created;
        for (size_t i = 0; i < _entities.size(); ++i)
            created.push_back(_world.createEntity());

        for (size_t i = 0; i < _entities.size(); ++i)
            for (const ComponentInstance& ci : _entities[i].components)
                if (const WorldRegistry::Entry* e = _reg.find(ci.name)) e->add(_world, created[i], ci, created);

        return created;
    }

    inline std::vector<ee::ecs::EntityID> loadSceneIntoWorld(ee::ecs::World& _world, const SceneInfo& _scene,
                                                             const WorldRegistry& _reg) {
        std::vector<ee::ecs::EntityID> created = spawnEntitys(_world, _scene.entities, _reg);
        _world.flush();
        return created;
    }

    struct SpawnParams {
        ee::math::Vector<3, float> position{};
        ee::math::Vector<3, float> euler{};
        ee::ecs::EntityID parent = ee::core::EntityRef::kNone;
    };

    inline std::vector<ee::ecs::EntityID> instantiatePrefab(ee::ecs::World& _world, const SceneInfo& _prefab,
                                                            const WorldRegistry& _reg, const SpawnParams& _p = {}) {

        std::vector<ee::ecs::EntityID> created = spawnEntitys(_world, _prefab.entities, _reg);

        for (size_t i = 0; i < created.size(); ++i) {
            TransformComponent* transform = _world.getComponent<TransformComponent>(created[i]);

            if (transform == nullptr) continue;
            if (transform->parent.valid()) continue;

            transform->parent.id = _p.parent;
            transform->position = _p.position;
            transform->euler = _p.euler;
        }

        return created;
    }

    inline SceneInfo snapshotWorld(ee::ecs::World& _world, const std::vector<ee::ecs::EntityID>& _ents,
                                   const SceneInfo& _scene, const WorldRegistry& _reg) {
        SceneInfo out;
        out.name = _scene.name;
        out.entities.reserve(_ents.size());
        for (size_t i = 0; i < _ents.size(); ++i) {
            ee::ecs::EntityID id = _ents[i];
            EntityInfo ent;
            ent.name = i < _scene.entities.size() ? _scene.entities[i].name : std::string();

            std::vector<std::string> order;
            if (i < _scene.entities.size())
                for (const ComponentInstance& ci : _scene.entities[i].components)
                    order.push_back(ci.name);
            for (const std::string& n : _reg.names())
                if (std::find(order.begin(), order.end(), n) == order.end()) order.push_back(n);

            for (const std::string& n : order)
                if (const WorldRegistry::Entry* e = _reg.find(n))
                    if (e->has(_world, id)) ent.components.push_back(e->save(_world, id, _ents));
            out.entities.push_back(std::move(ent));
        }
        return out;
    }
} // namespace ee::scene
