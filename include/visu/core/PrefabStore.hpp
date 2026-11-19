#pragma once
#include "visu/core/SceneInfo.hpp"
#include <filesystem>
#include <memory>


namespace ee::core {


    struct Prefab {
      
        std::filesystem::path path;
        SceneInfo data;  

    };

    std::shared_ptr<const Prefab> getPrefab(const std::filesystem::path& _path);

    bool savePrefab(const std::filesystem::path& _file, SceneInfo _data);

}