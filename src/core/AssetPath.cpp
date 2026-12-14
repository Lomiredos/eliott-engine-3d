#include "visu/core/AssetPath.hpp"

namespace {
    std::filesystem::path g_assetBaseDir;
}

namespace ee::core {

    void setAssetBaseDir(const std::filesystem::path& _dir) { g_assetBaseDir = _dir; }

    std::filesystem::path assetPath(const std::string& _path) {
        std::filesystem::path path(_path);

        if (_path.empty()) return path;

        return (path.is_absolute() ? path : g_assetBaseDir / path).lexically_normal();
    }
}
