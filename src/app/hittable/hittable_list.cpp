#include "hittable.hpp"
#include "hittable_list.hpp"
#include "../../core/interval.hpp"

#include <memory>
#include <vector>


HittableList::HittableList() {
}

HittableList::HittableList(std::shared_ptr<Hittable> object) {
  Add(object);
}

void HittableList::Clear() {
  objects.clear();
}

void HittableList::Add(std::shared_ptr<Hittable> object) {
  objects.push_back(object);
  bbox_ = Aabb{bbox_, object->BoundingBox()};
}

bool HittableList::Hit(const Ray& r, Interval ray_t, HitRecord& rec) const {
  HitRecord temp_rec;
  bool hit_anything = false;
  auto closest_so_far = ray_t.max;

  for (const auto& object : objects) {
    if (object->Hit(r, Interval(ray_t.min, closest_so_far), temp_rec)) {
      hit_anything = true;
      closest_so_far = temp_rec.t;
      rec = temp_rec;
    }
  }

  return hit_anything;
}

Aabb HittableList::BoundingBox() const {
  return bbox_;
}

void HittableList::Draw(const DrawOptions& options) const {
  for (const auto& object : objects) {
    object->Draw(options);
  }
}
