#include "app/raytracing/hittable/sphere.hpp"
#include "app/raytracing/material/material.hpp"
#include "core/constants.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/fmt/bundled/core.h>


Sphere::Sphere(Point3 _center, double _radius, std::shared_ptr<Material> _material)
  : center1_(_center), radius_(_radius), mat_(_material)
{
  auto rvec = Vec3(radius_, radius_, radius_);
  bbox_ = Aabb(center1_ - rvec, center1_ + rvec);

  spdlog::trace("Creating sphere at ({:0.2f},{:0.2f},{:0.2f}) with radius {:0.2f}", center1_.x, center1_.y, center1_.z, radius_);
  spdlog::trace("Creating bounding box from ({:0.2f},{:0.2f},{:0.2f}) to ({:0.2f},{:0.2f},{:0.2f})", bbox_.x.min, bbox_.y.min, bbox_.z.min, bbox_.x.max, bbox_.y.max, bbox_.z.max);
}

Sphere::Sphere(Point3 _center1, Point3 _center2, double _radius, std::shared_ptr<Material> _material)
    : center1_(_center1), radius_(_radius), mat_(_material), is_moving_(true)
{
  auto rvec = Vec3(radius_, radius_, radius_);
  Aabb box1(_center1 - rvec, _center1 + rvec);
  Aabb box2(_center2 - rvec, _center2 + rvec);
  bbox_ = Aabb(box1, box2);

  center_vec_ = _center2 - _center1;
}

bool Sphere::Hit(const Ray& r, Interval ray_t, HitRecord& rec) const {
  Point3 center0 = is_moving_ ? Sphere::Center(r.GetTime()) : center1_;
  Vec3 oc = r.GetOrigin() - center0;
  auto a = r.GetDirection().LengthSquared();
  auto half_b = Vec3::Dot(oc, r.GetDirection());
  auto c = oc.LengthSquared() - radius_ * radius_;

  auto discriminant = half_b * half_b - a * c;
  if (discriminant < 0) {
    return false;
  }

  auto sqrtd = sqrt(discriminant);

  // Find nearest root that lies in acceptable range
  auto root = (-half_b - sqrtd) / a;
  if (!ray_t.Surrounds(root)) {
    root = (-half_b + sqrtd) / a;
    if (!ray_t.Surrounds(root)) {
      return false;
    }
  }

  rec.t = root;
  rec.p = r.At(rec.t);
  Vec3 outward_normal = (rec.p - center0) / radius_;
  rec.SetFaceNormal(r, outward_normal);
  GetSphereUV(Point3::FromVec3(outward_normal), rec.u, rec.v);
  rec.mat = mat_;

  return true;
}

Aabb Sphere::BoundingBox() const {
  return bbox_;
}

void Sphere::GetSphereUV(const Point3& p, double& u, double& v) {
  // p: a given point on the sphere of radius one, centered at the origin
  // u: returned value [0, 1] of angle around the Y axis from X=-1
  // v: returned value [0, 1] of angle from Y=-1 to Y=+1
  //      <1 0 0> yields <0.50 0.50>      <-1  0  0> yields <0.00 0.50>
  //      <0 1 0> yields <0.50 1.00>      < 0 -1  0> yields <0.50 0.00>
  //      <0 0 1> yields <0.25 0.50>      < 0  0 -1> yields <0.75 0.50>

  auto theta = acos(-p.y);
  auto phi = atan2(-p.z, p.x) + constants::kPi;

  u = phi / (2 * constants::kPi);
  v = theta / constants::kPi;
}
