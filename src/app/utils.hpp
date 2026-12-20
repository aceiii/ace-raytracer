#pragma once

#include "../core/vec3.hpp"
#include "../extern/raylib_namespaced.hpp"

namespace utils {

  inline raylib::Vector3 ToVector3(const Vec3& vec) {
    return raylib::Vector3 {
      static_cast<float>(vec.x()),
      static_cast<float>(vec.y()),
      static_cast<float>(vec.z())
    };
  }

  inline Vec3 FromVector3(const raylib::Vector3& vec) {
    return Vec3 {
      static_cast<double>(vec.x),
      static_cast<double>(vec.y),
      static_cast<double>(vec.z)
    };
  }

}
