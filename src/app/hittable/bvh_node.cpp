#include "bvh_node.hpp"
#include "../../core/random.hpp"

#include <spdlog/spdlog.h>


static inline bool BoxCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b, int axis_index) {
  return a->BoundingBox().Axis(axis_index).min < b->BoundingBox().Axis(axis_index).min;
}

static inline bool BoxCompareX(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
  return BoxCompare(a, b, 0);
}

static inline bool BoxCompareY(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
  return BoxCompare(a, b, 1);
}

static inline bool BoxCompareZ(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
  return BoxCompare(a, b, 2);
}

BvhNode::BvhNode(const HittableList& list) : BvhNode(list.objects, 0, list.objects.size()) {}

BvhNode::BvhNode(const std::vector<std::shared_ptr<Hittable>>& src_objects, size_t start, size_t end) {
  spdlog::trace("Creating bvh node for hittalbes: [{}, {}]", start, end);

  auto objects = src_objects; // create modifiable array of source objects

  int axis = Random::Shared().NextInt(0, 2);
  auto comparator = (axis == 0) ? BoxCompareX
                  : (axis == 1) ? BoxCompareY
                                : BoxCompareZ;

  size_t object_span = end - start;

  if (object_span == 1) {
    left_ = right_ = objects[start];
  } else if (object_span == 2) {
    if (comparator(objects[start], objects[start + 1])) {
      left_ = objects[start];
      right_ = objects[start + 1];
    } else {
      left_ = objects[start + 1];
      right_ = objects[start];
    }
  } else {
    std::sort(objects.begin() + start, objects.begin() + end, comparator);

    auto mid = start + object_span / 2;
    left_ = std::make_shared<BvhNode>(objects, start, mid);
    right_ = std::make_shared<BvhNode>(objects, mid, end);
  }

  bbox_ = Aabb(left_->BoundingBox(), right_->BoundingBox());
}

bool BvhNode::Hit(const Ray& r, Interval ray_t, HitRecord& rec) const {
  if (!bbox_.Hit(r, ray_t)) {
    return false;
  }

  bool hit_left_ = left_->Hit(r, ray_t, rec);
  bool hit_right_ = right_->Hit(r, Interval(ray_t.min, hit_left_ ? rec.t : ray_t.max), rec);

  return hit_left_ || hit_right_;
}

Aabb BvhNode::BoundingBox() const {
  return bbox_;
}
