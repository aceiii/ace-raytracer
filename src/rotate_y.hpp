#pragma once

#include "angle.hpp"
#include "hittable.hpp"


class rotate_y : public Hittable {
public:
  rotate_y(std::shared_ptr<Hittable> p, Angle angle);

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override;
  Aabb BoundingBox() const override;
  void Draw(const DrawOptions& options) const override;

private:
  std::shared_ptr<Hittable> object;
  double sin_theta_;
  double cos_theta_;
  Angle angle_;
  Aabb bbox_;
};
