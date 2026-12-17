#pragma once

#include "hittable.hpp"
#include "hittable_list.hpp"
#include "random.hpp"
#include "ray.hpp"


#include <algorithm>
#include <spdlog/spdlog.h>


class BvhNode : public Hittable {
public:
  BvhNode(const HittableList& list);
  BvhNode(const std::vector<std::shared_ptr<Hittable>>& src_objects, size_t start, size_t end);

  bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override;
  Aabb BoundingBox() const override;
  void Draw(const DrawOptions& options) const override;

private:
  std::shared_ptr<Hittable> left_;
  std::shared_ptr<Hittable> right_;
  Aabb bbox_;

};
