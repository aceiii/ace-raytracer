#pragma once

#include "hittable.hpp"
#include "../../core/interval.hpp"

#include <memory>
#include <vector>


class HittableList : public Hittable {
public:
    std::vector<std::shared_ptr<Hittable>> objects;

    HittableList();
    HittableList(std::shared_ptr<Hittable> object);

    void Clear();
    void Add(std::shared_ptr<Hittable> object);
    bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override;
    Aabb BoundingBox() const override;

    void Draw(const DrawOptions& options) const override;

private:
    Aabb bbox_;
};
