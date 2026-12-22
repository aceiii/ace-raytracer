#pragma once

#include "app/raytracing/hittable/hittable.hpp"
#include "app/raytracing/material/material.hpp"
#include "core/aabb.hpp"
#include "core/point3.hpp"

#include <memory>


class Quad : public Hittable {
public:
  Quad(const Point3& _Q, const Vec3& _u, const Vec3& _v, std::shared_ptr<Material> m);

  Aabb BoundingBox() const override;
  bool Hit(const Ray&r, Interval ray_t, HitRecord& rec) const override;
  void Draw(const DrawOptions& options) const override;

  virtual void SetBoundingBox();
  virtual bool IsInterior(double a, double b, HitRecord& rec) const;

private:
  Point3 Q_;
  Vec3 u_, v_;
  std::shared_ptr<Material> mat_;
  Aabb bbox_;
  Vec3 normal_;
  double D_;
  Vec3 w_;
};
