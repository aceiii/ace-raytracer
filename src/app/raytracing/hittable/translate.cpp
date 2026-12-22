#include "translate.hpp"


Translate::Translate(std::shared_ptr<Hittable> p, const Vec3& displacement)
    : object_(p), offset_(displacement)
{
  bbox_ = object_->BoundingBox() + offset_;
}

bool Translate::Hit(const Ray& r, Interval ray_t, HitRecord& rec) const {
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

Aabb Translate::BoundingBox() const {
  return bbox_;
}
