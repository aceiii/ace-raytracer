#pragma once

#include "point3.hpp"
#include "vec3.hpp"
#include "vec3_utils.hpp"


class Ray {
public:
  Ray() = default;
  Ray(const point3& origin, const Vec3& direction)
    : origin_{origin}, direction_{direction}, time_{0.0}
  {}

  Ray(const point3& origin, const Vec3& direction, double time = 0.0)
    : origin_{origin}, direction_{direction}, time_{time}
  {}

  inline point3 GetOrigin() const { return origin_; }
  inline Vec3 GetDirection() const { return direction_; }
  inline double GetTime() const { return time_; }

  inline point3 at(double t) const {
    using namespace utils::vec3;
    return origin_ + t * direction_;
  }

private:
  point3 origin_;
  Vec3 direction_;
  double time_;
};
