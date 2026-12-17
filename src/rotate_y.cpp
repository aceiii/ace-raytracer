#include "rotate_y.hpp"


rotate_y::rotate_y(std::shared_ptr<Hittable> p, Angle angle) : object(p), angle_(angle) {
  auto radians = angle.ToRadians();
  sin_theta_ = sin(radians);
  cos_theta_ = cos(radians);
  bbox_ = object->BoundingBox();

  Point3 min(constants::kInfinity, constants::kInfinity, constants::kInfinity);
  Point3 max(-constants::kInfinity, -constants::kInfinity, -constants::kInfinity);

  for (int i = 0; i < 2; i += 1) {
    for (int j = 0; j < 2; j += 1) {
      for (int k = 0; k < 2; k += 1) {
        auto x = i * bbox_.x.max + (1 - i) * bbox_.x.min;
        auto y = j * bbox_.y.max + (1 - j) * bbox_.y.min;
        auto z = k * bbox_.z.max + (1 - k) * bbox_.z.min;

        auto new_x = cos_theta_ * x + sin_theta_ * z;
        auto new_z = -sin_theta_ * x + cos_theta_ * z;

        Vec3 tester(new_x, y, new_z);
        for (int c = 0; c < 3; c += 1) {
          min[c] = fmin(min[c], tester[c]);
          max[c] = fmax(max[c], tester[c]);
        }
      }
    }
  }
}

bool rotate_y::Hit(const Ray& r, Interval ray_t, HitRecord& rec) const {
  // convert from world to object space
  auto origin = r.GetOrigin();
  auto direction = r.GetDirection();

  origin[0] = cos_theta_ * r.GetOrigin()[0] - sin_theta_ * r.GetOrigin()[2];
  origin[2] = sin_theta_ * r.GetOrigin()[0] + cos_theta_ * r.GetOrigin()[2];

  direction[0] = cos_theta_ * r.GetDirection()[0] - sin_theta_ * r.GetDirection()[2];
  direction[2] = sin_theta_ * r.GetDirection()[0] + cos_theta_ * r.GetDirection()[2];

  Ray rotated_r(origin, direction, r.GetTime());

  if (!object->Hit(rotated_r, ray_t, rec)) {
      return false;
  }

  // convert from object to world space
  auto p = rec.p;
  p[0] = cos_theta_ * rec.p[0] + sin_theta_ * rec.p[2];
  p[2] = -sin_theta_ * rec.p[0] + cos_theta_ * rec.p[2];

  auto normal = rec.normal;
  normal[0] = cos_theta_ * rec.normal[0] + sin_theta_ * rec.normal[2];
  normal[2] = -sin_theta_ * rec.normal[0] + cos_theta_ * rec.normal[2];

  rec.p = p;
  rec.normal = normal;

  return true;
}

Aabb rotate_y::BoundingBox() const {
  return bbox_;
}
