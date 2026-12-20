#pragma once

#include "hit_record.hpp"
#include "../../core/aabb.hpp"
#include "../../core/interval.hpp"
#include "../../core/ray.hpp"


struct DrawOptions;

class Hittable {
public:
  virtual ~Hittable() = default;

  virtual bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const = 0;
  virtual Aabb BoundingBox() const = 0;
  virtual void Draw(const DrawOptions& options) const = 0;
};
