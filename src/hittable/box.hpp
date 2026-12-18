#pragma once

#include "hittable_list.hpp"
#include "quad.hpp"
#include "../material/material.hpp"
#include "../point3.hpp"

#include <memory>


std::shared_ptr<HittableList> Box(const Point3& a, const Point3& b, std::shared_ptr<Material> mat) {
  auto sides = std::make_shared<HittableList>();

  Point3 min{std::max(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
  Point3 max{std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};

  Vec3 dx{max.x - min.x, 0, 0};
  Vec3 dy{0, max.y - min.y, 0};
  Vec3 dz{0, 0, max.z - min.z};

  sides->Add(std::make_shared<Quad>(Point3{min.x, min.y, max.z},  dx,  dy, mat)); // front
  sides->Add(std::make_shared<Quad>(Point3{max.x, min.y, max.z}, -dz,  dy, mat)); // right
  sides->Add(std::make_shared<Quad>(Point3{max.x, min.y, min.z}, -dx,  dy, mat)); // back
  sides->Add(std::make_shared<Quad>(Point3{min.x, min.y, min.z},  dz,  dy, mat)); // left
  sides->Add(std::make_shared<Quad>(Point3{min.x, max.y, max.z},  dx, -dz, mat)); // top
  sides->Add(std::make_shared<Quad>(Point3{min.x, min.y, min.z},  dx,  dz, mat)); // bottom

  return sides;
}
