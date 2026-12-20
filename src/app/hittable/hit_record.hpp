#pragma once

#include "../../core/point3.hpp"
#include "../../core/ray.hpp"
#include "../../core/vec3.hpp"

#include <memory>


class Material;

struct HitRecord {
public:
  Point3 p;
  Vec3 normal;
  std::shared_ptr<Material> mat;
  double t;
  double u;
  double v;
  bool front_face;

  void SetFaceNormal(const Ray& r, const Vec3& outward_normal);
};
