#pragma once

#include "hittable.hpp"


class Translate : public Hittable {
public:
  Translate(std::shared_ptr<Hittable> p, const Vec3& displacement);

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override;
  Aabb BoundingBox() const override;
  void Draw(const DrawOptions& options) const override;

private:
  std::shared_ptr<Hittable> object_;
  Vec3 offset_;
  Aabb bbox_;

};
