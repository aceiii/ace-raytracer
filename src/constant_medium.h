#ifndef __CONSTANT_MEDIUM_H__
#define __CONSTANT_MEDIUM_H__

#include "colour.hpp"
#include "constants.hpp"
#include "isotropic.hpp"
#include "material.hpp"
#include "hittable.hpp"
#include "random.hpp"

#include "texture.h"

#include <memory>
#include <spdlog/spdlog.h>


class constant_medium : public Hittable {
public:
    constant_medium(std::shared_ptr<Hittable> b, double d, std::shared_ptr<texture> a)
        : boundary(b), phase_function(std::make_shared<isotropic>(a)), neg_inv_density(-1/d)
    {}

    constant_medium(std::shared_ptr<Hittable> b, double d, Colour c)
        : boundary(b), phase_function(std::make_shared<isotropic>(c)), neg_inv_density(-1/d)
    {}

    bool Hit(const Ray& r, Interval ray_t, HitRecord& rec) const override {
        // print samples when debugging when enableDebug set to true
        const bool enableDebug = false;
        const bool debugging = enableDebug && Random::Shared().NextDouble() < 0.00001;

        HitRecord rec1, rec2;

        if (!boundary->Hit(r, Interval::kUniverse, rec1)) {
            return false;
        }

        if (!boundary->Hit(r, Interval(rec1.t + 0.0001, constants::kInfinity), rec2)) {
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
        auto hit_distance = neg_inv_density * log(Random::Shared().NextDouble());

        if (hit_distance > distance_inside_boundary) {
            return false;
        }

        rec.t = rec1.t + hit_distance / ray_length;
        rec.p = r.at(rec.t);

        if (debugging) {
            spdlog::trace("hit_distance = {:0.3f}, rec.t={:0.3f}, rec.p = ({:.2f},{:.2f},{:.2f})", hit_distance, rec.t, rec.p.x, rec.p.y, rec.p.z);
        }

        rec.normal = Vec3(1, 0, 0); // arbitrary
        rec.front_face = true; // also arbitrary
        rec.mat = phase_function;

        return true;
    }

    Aabb BoundingBox() const override {
        return boundary->BoundingBox();
    }

    void Draw(const DrawOptions& options) const override;

private:
    std::shared_ptr<Hittable> boundary;
    std::shared_ptr<Material> phase_function;
    double neg_inv_density;
};

#endif//__CONSTANT_MEDIUM_H__
