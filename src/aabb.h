#pragma once

#include "ray.hpp"

#include "interval.h"
#include "vec3.hpp"


class Aabb {
public:
    interval x, y, z;

    Aabb() {} // default is empty because intervals are empty

    Aabb(const interval& ix, const interval& iy, const interval& iz)
        : x(ix), y(iy), z(iz) {}

    Aabb(const Point3& a, const Point3& b) {
        // treat input points are extremes for bounding box
        x = interval(fmin(a[0], b[0]), fmax(a[0], b[0]));
        y = interval(fmin(a[1], b[1]), fmax(a[1], b[1]));
        z = interval(fmin(a[2], b[2]), fmax(a[2], b[2]));
    }

    Aabb(const Aabb& box0, const Aabb& box1) {
        x = interval(box0.x, box1.x);
        y = interval(box0.y, box1.y);
        z = interval(box0.z, box1.z);
    }

    Aabb Pad() {
        // return an aabb that has sides no narrower tahn some delta, padding if necessary
        double delta = 0.0001;
        interval new_x = (x.size() >= delta) ? x : x.expand(delta);
        interval new_y = (y.size() >= delta) ? y : y.expand(delta);
        interval new_z = (z.size() >= delta) ? z : z.expand(delta);

        return Aabb(new_x, new_y, new_z);
    }

    const interval& Axis(int n) const {
        if (n == 1) {
            return y;
        }
        if (n == 2) {
            return z;
        }
        return x;
    }

    // bool Hit(const Ray& r, interval ray_t) const {
    //     for (int a = 0; a < 3; a += 1) {
    //         auto t0 = fmin((Axis(a).min - r.origin()[a]) / r.direction()[a],
    //                        (Axis(a).max - r.origin()[a]) / r.direction()[a]);

    //         auto t1 = fmax((Axis(a).min - r.origin()[a]) / r.direction()[a],
    //                        (Axis(a).max - r.origin()[a]) / r.direction()[a]);

    //         ray_t.min = fmax(t0, ray_t.min);
    //         ray_t.max = fmin(t1, ray_t.max);

    //         if (ray_t.max <= ray_t.min) {
    //             return false;
    //         }
    //     }
    //     return true;
    // }

    // optimized version by Andrew Kensler from Pixar
    bool Hit(const Ray& r, interval ray_t) const {
        for (int a = 0; a < 3; a += 1) {
            auto invD = 1 / r.GetDirection()[a];
            auto orig = r.GetOrigin()[a];

            auto t0 = (Axis(a).min - orig) * invD;
            auto t1 = (Axis(a).max - orig) * invD;

            if (invD < 0) {
                std::swap(t0, t1);
            }

            if (t0 > ray_t.min) {
                ray_t.min = t0;
            }

            if (t1 < ray_t.max) {
                ray_t.max = t1;
            }

            if (ray_t.max <= ray_t.min) {
                return false;
            }
        }
        return true;
    }

    inline Vec3 Min() const {
        return {
            x.min,
            y.min,
            z.min,
        };
    }

    inline Vec3 Max() const {
        return {
            x.max,
            y.max,
            z.max,
        };
    }

    inline Vec3 Size() const {
        return {
            x.size(),
            y.size(),
            z.size(),
        };
    }
};

inline Aabb operator+(const Aabb& bbox, const Vec3& offset) {
    return Aabb(bbox.x + offset.x(), bbox.y + offset.y(), bbox.z + offset.z());
}

inline Aabb operator+(const Vec3& offset, const Aabb& bbox) {
    return bbox + offset;
}
