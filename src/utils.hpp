#pragma once

#include "vec3.h"

#include <raylib.h>


namespace utils {

  inline Vector3 ToVector3(const vec3& vec) {
    return Vector3 {
      static_cast<float>(vec.x()),
      static_cast<float>(vec.y()),
      static_cast<float>(vec.z())
    };
  }

  inline vec3 FromVector3(const Vector3& vec) {
    return vec3 {
      static_cast<double>(vec.x),
      static_cast<double>(vec.y),
      static_cast<double>(vec.z)
    };
  }

}
