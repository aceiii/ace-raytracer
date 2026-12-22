#pragma once

#include "app/raytracing/hittable/hittable.hpp"
#include "app/raytracing/material/material.hpp"
#include "core/aabb.hpp"
#include "core/point3.hpp"
#include "core/vec3.hpp"


class Sphere : public Hittable {
public:
  // stationary
  Sphere(Point3 _center, double _radius, std::shared_ptr<Material> _material);

  // moving sphere
  Sphere(Point3 _center1, Point3 _center2, double _radius, std::shared_ptr<Material> _material);

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override;
  Aabb BoundingBox() const override;
  void Draw(const DrawOptions& options) const override;

private:
  Point3 center1_;
  double radius_;
  std::shared_ptr<Material> mat_;
  bool is_moving_;
  Vec3 center_vec_;
  Aabb bbox_;

  inline Point3 Center(double time) const {
    return center1_ + time * center_vec_;
  }

  static void GetSphereUV(const Point3& p, double& u, double& v);
};
