#include "app/raytracing/hittable/constant_medium.hpp"
#include "app/raytracing/material/isotropic.hpp"
#include "core/constants.hpp"

#include <spdlog/spdlog.h>


ConstantMedium::ConstantMedium(std::shared_ptr<Hittable> b, double d, std::shared_ptr<Texture> a)
  : boundary_(b), phase_function_(std::make_shared<Isotropic>(a)), neg_inv_density_(-1/d)
{}

ConstantMedium::ConstantMedium(std::shared_ptr<Hittable> b, double d, Colour c)
  : boundary_(b), phase_function_(std::make_shared<Isotropic>(c)), neg_inv_density_(-1/d)
{}

bool ConstantMedium::Hit(const Ray& r, Interval ray_t, HitRecord& rec) const {
  // print samples when debugging when enableDebug set to true
  const bool enableDebug = false;
  const bool debugging = enableDebug && Random::Shared().NextDouble() < 0.00001;

  HitRecord rec1, rec2;

  if (!boundary_->Hit(r, Interval::kUniverse, rec1)) {
    return false;
  }

  if (!boundary_->Hit(r, Interval(rec1.t + 0.0001, constants::kInfinity), rec2)) {
    return false;
  }

  if (debugging) {
    spdlog::trace("ray_tmin = {:0.3f}, ray_tmax = {:0.3f}", rec1.t, rec2.t);
  }

  if (rec1.t < ray_t.min) {
    rec1.t = ray_t.min;
  }
  if (rec2.t > ray_t.max) {
    rec2.t = ray_t.max;
  }

  if (rec1.t >= rec2.t) {
    return false;
  }

  if (rec1.t < 0) {
    rec1.t = 0;
  }

  auto ray_length = r.GetDirection().Length();
  auto distance_inside_boundary = (rec2.t - rec1.t) * ray_length;
  auto hit_distance = neg_inv_density_ * log(Random::Shared().NextDouble());

  if (hit_distance > distance_inside_boundary) {
    return false;
  }

  rec.t = rec1.t + hit_distance / ray_length;
  rec.p = r.At(rec.t);

  if (debugging) {
    spdlog::trace("hit_distance = {:0.3f}, rec.t={:0.3f}, rec.p = ({:.2f},{:.2f},{:.2f})", hit_distance, rec.t, rec.p.x, rec.p.y, rec.p.z);
  }

  rec.normal = Vec3(1, 0, 0); // arbitrary
  rec.front_face = true; // also arbitrary
  rec.mat = phase_function_;

  return true;
}

Aabb ConstantMedium::BoundingBox() const {
  return boundary_->BoundingBox();
}
