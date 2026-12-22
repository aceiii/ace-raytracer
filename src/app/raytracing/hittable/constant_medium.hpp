#pragma once

#include "app/raytracing/hittable/hittable.hpp"
#include "app/raytracing/material/material.hpp"
#include "app/raytracing/texture/texture.hpp"
#include "core/colour.hpp"
#include "core/random.hpp"

#include <memory>


class ConstantMedium : public Hittable {
public:
  ConstantMedium(std::shared_ptr<Hittable> b, double d, std::shared_ptr<Texture> a);
  ConstantMedium(std::shared_ptr<Hittable> b, double d, Colour c);

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override;
  Aabb BoundingBox() const override;
  void Draw(const DrawOptions& options) const override;

private:
  std::shared_ptr<Hittable> boundary_;
  std::shared_ptr<Material> phase_function_;
  double neg_inv_density_;

};
