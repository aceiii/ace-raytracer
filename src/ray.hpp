#pragma once

#include "point3.hpp"
#include "vec3.hpp"


class Ray {
public:
  Ray() = default;
  Ray(const Point3& origin, const Vec3& direction)
    : origin_{origin}, direction_{direction}, time_{0.0}
  {}

  Ray(const Point3& origin, const Vec3& direction, double time = 0.0)
    : origin_{origin}, direction_{direction}, time_{time}
  {}

  inline Point3 GetOrigin() const { return origin_; }
  inline Vec3 GetDirection() const { return direction_; }
  inline double GetTime() const { return time_; }

  inline Point3 at(double t) const {
    return origin_ + t * direction_;
  }

private:
  Point3 origin_{};
  Vec3 direction_{};
  double time_{};
};
