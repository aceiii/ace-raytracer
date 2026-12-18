#pragma once

#include "../aabb.hpp"
#include "../hit_record.hpp"
#include "../interval.hpp"
#include "../ray.hpp"


struct DrawOptions;

class Hittable {
public:
  virtual ~Hittable() = default;

  virtual bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const = 0;
  virtual Aabb BoundingBox() const = 0;
  virtual void Draw(const DrawOptions& options) const = 0;
};
