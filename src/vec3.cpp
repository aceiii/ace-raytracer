#include "vec3.hpp"
#include "random.hpp"


double Vec3::Dot(const Vec3& u, const Vec3& v) {
  return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
}

Vec3 Vec3::Cross(const Vec3& u, const Vec3& v) {
  return Vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
              u.e[2] * v.e[0] - u.e[0] * v.e[2],
              u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

Vec3 Vec3::UnitVector(const Vec3& v) {
  return v / v.GetLength();
}

Vec3 Vec3::Random() {
  return Vec3(Random::Shared().NextDouble(), Random::Shared().NextDouble(), Random::Shared().NextDouble());
}

Vec3 Vec3::Random(double min, double max) {
  return Vec3(Random::Shared().NextDouble(min, max), Random::Shared().NextDouble(min, max), Random::Shared().NextDouble(min, max));
}

Vec3 Vec3::RandomInUnitDisk() {
  while (true) {
    auto p = Vec3(Random::Shared().NextDouble(-1, 1), Random::Shared().NextDouble(-1, 1), 0);
    if (p.GetLengthSquared() < 1) {
      return p;
    }
  }
}

Vec3 Vec3::RandomInUnitSphere() {
  while (true) {
    auto p = Vec3::Random(-1, 1);
    if (p.GetLengthSquared() < 1) {
      return p;
    }
  }
}

Vec3 Vec3::RandomInUnitVector() {
  return UnitVector(RandomInUnitSphere());
}

Vec3 Vec3::RandomOnHemisphere(const Vec3& normal) {
  Vec3 on_unit_sphere = RandomInUnitVector();
  if (Dot(on_unit_sphere, normal) > 0.0) {
    return on_unit_sphere;
  }
  return -on_unit_sphere;
}

Vec3 Vec3::Reflect(const Vec3& v, const Vec3& n) {
  return v - 2 * Dot(v, n) * n;
}

Vec3 Vec3::Refract(const Vec3& uv, const Vec3& n, double etai_over_etat) {
  auto cos_theta = fmin(Dot(-uv, n), 1.0);
  Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
  Vec3 r_out_parallel = -std::sqrt(fabs(1.0 - r_out_perp.GetLengthSquared())) * n;
  return r_out_perp + r_out_parallel;
}
