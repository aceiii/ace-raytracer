#pragma once

#include "interval.hpp"
#include "ray.hpp"
#include "vec3.hpp"


class Aabb {
public:
    Interval x, y, z;

    Aabb() {} // default is empty because intervals are empty

    Aabb(const Interval& ix, const Interval& iy, const Interval& iz)
        : x(ix), y(iy), z(iz) {}

    Aabb(const Point3& a, const Point3& b) {
        // treat input points are extremes for bounding box
        x = Interval(fmin(a[0], b[0]), fmax(a[0], b[0]));
        y = Interval(fmin(a[1], b[1]), fmax(a[1], b[1]));
        z = Interval(fmin(a[2], b[2]), fmax(a[2], b[2]));
    }

    Aabb(const Aabb& box0, const Aabb& box1) {
        x = Interval(box0.x, box1.x);
        y = Interval(box0.y, box1.y);
        z = Interval(box0.z, box1.z);
    }

    Aabb Pad() {
        // return an aabb that has sides no narrower tahn some delta, padding if necessary
        double delta = 0.0001;
        Interval new_x = (x.Size() >= delta) ? x : x.Expand(delta);
        Interval new_y = (y.Size() >= delta) ? y : y.Expand(delta);
        Interval new_z = (z.Size() >= delta) ? z : z.Expand(delta);

        return Aabb(new_x, new_y, new_z);
    }

    const Interval& Axis(int n) const {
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
    bool Hit(const Ray& r, Interval ray_t) const {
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
            x.Size(),
            y.Size(),
            z.Size(),
        };
    }
};

inline Aabb operator+(const Aabb& bbox, const Vec3& offset) {
    return Aabb(bbox.x + offset.x(), bbox.y + offset.y(), bbox.z + offset.z());
}

inline Aabb operator+(const Vec3& offset, const Aabb& bbox) {
    return bbox + offset;
}
