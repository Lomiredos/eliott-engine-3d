#include "visu/core/PrefabStore.hpp"
#include <filesystem>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <cstdio>
#include <optional>

#include "visu/core/AssetPath.hpp"
#include "visu/core/SceneInfo.hpp"

namespace {
    std::unordered_map<std::string, std::shared_ptr<ee::core::Prefab>> g_prefabCache;
    std::unordered_set<std::string> g_prefabErrors;
} // namespace

namespace ee::core {

    std::shared_ptr<const Prefab> getPrefab(const std::filesystem::path& _path) {
        if (_path.empty()) return nullptr;

        const std::filesystem::path full = assetPath(_path.string());
        const std::string key = full.string();

        if (auto it = g_prefabCache.find(key); it != g_prefabCache.end()) return it->second;

        std::optional<SceneInfo> data = loadScene(key);
        if (!data) {
            if (g_prefabErrors.insert(key).second)
                std::fprintf(stderr, "[PrefabStore] prefab introuvable : %s\n", key.c_str());
            return nullptr;
        }

        auto prefab = std::make_shared<Prefab>(Prefab{full, std::move(*data)});
        g_prefabCache.emplace(key, prefab);
        return prefab;
    }

    bool savePrefab(const std::filesystem::path& _file, SceneInfo _data) {
        std::filesystem::path full = assetPath(_file.string());
        if (!saveScene(_data, full)) return false;

        const std::string key = full.string();
        g_prefabCache.insert_or_assign(key, std::make_shared<Prefab>(full, std::move(_data)));
        g_prefabErrors.erase(key);
        return true;
    }

} // namespace ee::core