#ifndef __SPHERE_H__
#define __SPHERE_H__

#include "aabb.hpp"
#include "hittable.hpp"
#include "material.hpp"
#include "point3.hpp"
#include "vec3.hpp"


class sphere : public Hittable {
public:
  // stationary
  sphere(Point3 _center, double _radius, std::shared_ptr<Material> _material);

  // moving sphere
  sphere(Point3 _center1, Point3 _center2, double _radius, std::shared_ptr<Material> _material);

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override;
  Aabb BoundingBox() const override;
  void Draw(const DrawOptions& options) const override;

private:
  Point3 center1;
  double radius;
  std::shared_ptr<Material> mat;
  bool is_moving;
  Vec3 center_vec;
  Aabb bbox;

  inline Point3 center(double time) const {
    return center1 + time * center_vec;
  }

  static void get_sphere_uv(const Point3& p, double& u, double& v);
};

#endif// __SPHERE_H__
