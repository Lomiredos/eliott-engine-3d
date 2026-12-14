#pragma once

#include <filesystem>
#include <string>

namespace ee::core {
// Racine des assets (racine du projet) : les chemins relatifs sont resolus depuis elle.
void setAssetBaseDir(const std::filesystem::path &_dir);

std::filesystem::path assetPath(const std::string &_path);
} // namespace ee::core
