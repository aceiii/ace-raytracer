#pragma once

#include "vec3.hpp"

#include <iostream>

namespace utils::vec3 {

inline std::ostream& operator<<(std::ostream &out, const Vec3 &v) {
  return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

inline Vec3 operator+(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline Vec3 operator-(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline Vec3 operator*(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline Vec3 operator*(double t, const Vec3 &v) {
  return Vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

inline Vec3 operator*(const Vec3 &v, double t) {
  return t * v;
}

inline Vec3 operator/(Vec3 v, double t) {
  return (1/t) * v;
}

inline double Dot(const Vec3 &u, const Vec3 &v) {
  return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
}

inline Vec3 Cross(const Vec3 &u, const Vec3 &v) {
  return Vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
              u.e[2] * v.e[0] - u.e[0] * v.e[2],
              u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

inline Vec3 UnitVector(Vec3 v) {
  return v / v.GetLength();
}

inline Vec3 RandomInUnitDisk() {
  while (true) {
    auto p = Vec3(Random::Shared().NextDouble(-1, 1), Random::Shared().NextDouble(-1, 1), 0);
    if (p.GetLengthSquared() < 1) {
      return p;
    }
  }
}

inline Vec3 RandomInUnitSphere() {
  while (true) {
    auto p = Vec3::Random(-1, 1);
    if (p.GetLengthSquared() < 1) {
      return p;
    }
  }
}

inline Vec3 RandomInUnitVector() {
  return UnitVector(RandomInUnitSphere());
}

inline Vec3 RandomOnHemisphere(const Vec3& normal) {
  Vec3 on_unit_sphere = RandomInUnitVector();
  if (Dot(on_unit_sphere, normal) > 0.0) {
    return on_unit_sphere;
  }
  return -on_unit_sphere;
}

inline Vec3 Reflect(const Vec3& v, const Vec3& n) {
  return v - 2 * Dot(v, n) * n;
}

inline Vec3 Refract(const Vec3& uv, const Vec3& n, double etai_over_etat) {
  auto cos_theta = fmin(Dot(-uv, n), 1.0);
  Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
  Vec3 r_out_parallel = -std::sqrt(fabs(1.0 - r_out_perp.GetLengthSquared())) * n;
  return r_out_perp + r_out_parallel;
}

}
