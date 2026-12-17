#pragma once

#include "hittable.hpp"


class translate : public Hittable {
public:
  translate(std::shared_ptr<Hittable> p, const Vec3& displacement)
      : object(p), offset(displacement)
  {
    bbox = object->BoundingBox() + offset;
  }

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override {
    // move ray backwards by offset
    Ray offset_r(r.GetOrigin() - offset, r.GetDirection(), r.GetTime());

    // determine point of intersection
    if (!object->Hit(offset_r, ray_t, rec)) {
      return false;
    }

    // moe intersection point forwards by offset
    rec.p += offset;
    return true;
  }

  Aabb BoundingBox() const override {
    return bbox;
  }

  void Draw(const DrawOptions& options) const override;

private:
  std::shared_ptr<Hittable> object;
  Vec3 offset;
  Aabb bbox;
};
