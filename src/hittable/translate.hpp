#pragma once

#include "hittable.hpp"


class Translate : public Hittable {
public:
  Translate(std::shared_ptr<Hittable> p, const Vec3& displacement)
      : object_(p), offset_(displacement)
  {
    bbox_ = object_->BoundingBox() + offset_;
  }

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override {
    // move ray backwards by offset
    Ray offset_r(r.GetOrigin() - offset_, r.GetDirection(), r.GetTime());

    // determine point of intersection
    if (!object_->Hit(offset_r, ray_t, rec)) {
      return false;
    }

    // moe intersection point forwards by offset
    rec.p += offset_;
    return true;
  }

  Aabb BoundingBox() const override {
    return bbox_;
  }

  void Draw(const DrawOptions& options) const override;

private:
  std::shared_ptr<Hittable> object_;
  Vec3 offset_;
  Aabb bbox_;
};
