#pragma once

#include "random.hpp"

#include <cmath>


class Vec3 {
public:
  double e[3];

  Vec3() : e{0,0,0} {}
  Vec3(double e0, double e1, double e2): e{e0, e1, e2} {}

  inline double x() const { return e[0]; }
  inline double y() const { return e[1]; }
  inline double z() const { return e[2]; }

  inline Vec3 operator-() const { return Vec3(-e[0], -e[1], -e[2]); }
  inline double operator[](int i) const { return e[i]; }
  inline double& operator[](int i) { return e[i]; }

  Vec3& operator+=(const Vec3 &v) {
    e[0] += v.e[0];
    e[1] += v.e[1];
    e[2] += v.e[2];
    return *this;
  }

  Vec3& operator*=(double t) {
    e[0] *= t;
    e[1] *= t;
    e[2] *= t;
    return *this;
  }

  Vec3& operator/=(double t) {
    return *this *= 1/t;
  }

  double GetLength() const {
    return std::sqrt(GetLengthSquared());
  }

  inline double GetLengthSquared() const {
    return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
  }

  inline bool IsNearZero() const {
    auto s = 1e-8;
    return (fabs(e[0]) < s) && (fabs(e[1]) < s) && (fabs(e[2]) < s);
  }

  static Vec3 Random() {
    return Vec3(Random::Shared().NextDouble(), Random::Shared().NextDouble(), Random::Shared().NextDouble());
  }

  static Vec3 Random(double min, double max) {
    return Vec3(Random::Shared().NextDouble(min, max), Random::Shared().NextDouble(min, max), Random::Shared().NextDouble(min, max));
  }

};
