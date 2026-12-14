#pragma once

#include <memory>
#include <string>
namespace ee::core {

    struct Prefab;

    struct PrefabRef {
        std::string path;
        std::shared_ptr<const ee::core::Prefab> cached;
        bool valid() const { return !path.empty(); }
        explicit operator bool() const { return valid(); }
    };
} // namespace ee::core