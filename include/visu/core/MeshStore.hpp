#pragma once

#include "math/Vector.hpp"

#include <string>
#include <vector>

namespace ee::core {
struct CpuMesh {
  std::vector<float> verts; // format ee::render::kVertexFloats (MeshUtil.hpp)
  std::vector<unsigned int> idx;
  ee::math::Vector<3, float> aabbMin;
  ee::math::Vector<3, float> aabbMax;
  unsigned int gpu = 0;
  bool valid = false;
};

CpuMesh &getMesh(const std::string &_path);
} // namespace ee::core
