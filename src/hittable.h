#ifndef __HITTABLE_H__
#define __HITTABLE_H__

#include "ray.hpp"

#include "interval.h"
#include "aabb.h"
#include "angle.hpp"

#include <memory>


struct DrawOptions;

class material;

class hit_record {
public:
    point3 p;
    vec3 normal;
    std::shared_ptr<material> mat;
    double t;
    double u;
    double v;
    bool front_face;

    inline void set_face_normal(const Ray& r, const vec3& outward_normal) {
        // Sets the hit record normal vector
        // NOTE: the parameter `outward_normal` is assumed to have unit length

        front_face = dot(r.GetDirection(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

class hittable {
public:
    virtual ~hittable() = default;

    virtual bool hit(const Ray& r, interval ray_t, hit_record& rec) const = 0;
    virtual aabb bounding_box() const = 0;

    virtual void draw(const DrawOptions& options) const = 0;
};

class translate : public hittable {
public:
    translate(std::shared_ptr<hittable> p, const vec3& displacement)
        : object(p), offset(displacement)
    {
        bbox = object->bounding_box() + offset;
    }

    bool hit(const Ray& r, interval ray_t, hit_record& rec) const override {
        // move ray backwards by offset
        Ray offset_r(r.GetOrigin() - offset, r.GetDirection(), r.GetTime());

        // determine point of intersection
        if (!object->hit(offset_r, ray_t, rec)) {
            return false;
        }

        // moe intersection point forwards by offset
        rec.p += offset;
        return true;
    }

    aabb bounding_box() const override {
        return bbox;
    }

    void draw(const DrawOptions& options) const override;

private:
    std::shared_ptr<hittable> object;
    vec3 offset;
    aabb bbox;
};

class rotate_y : public hittable {
public:
    rotate_y(std::shared_ptr<hittable> p, Angle angle) : object(p), angle_(angle) {
        auto radians = angle.ToRadians();
        sin_theta = sin(radians);
        cos_theta = cos(radians);
        bbox = object->bounding_box();

        point3 min(constants::infinity, constants::infinity, constants::infinity);
        point3 max(-constants::infinity, -constants::infinity, -constants::infinity);

        for (int i = 0; i < 2; i += 1) {
            for (int j = 0; j < 2; j += 1) {
                for (int k = 0; k < 2; k += 1) {
                    auto x = i * bbox.x.max + (1 - i) * bbox.x.min;
                    auto y = j * bbox.y.max + (1 - j) * bbox.y.min;
                    auto z = k * bbox.z.max + (1 - k) * bbox.z.min;

                    auto new_x = cos_theta * x + sin_theta * z;
                    auto new_z = -sin_theta * x + cos_theta * z;

                    vec3 tester(new_x, y, new_z);
                    for (int c = 0; c < 3; c += 1) {
                        min[c] = fmin(min[c], tester[c]);
                        max[c] = fmax(max[c], tester[c]);
                    }
                }
            }
        }
    }

    bool hit(const Ray& r, interval ray_t, hit_record& rec) const override {
        // convert from world to object space
        auto origin = r.GetOrigin();
        auto direction = r.GetDirection();

        origin[0] = cos_theta * r.GetOrigin()[0] - sin_theta * r.GetOrigin()[2];
        origin[2] = sin_theta * r.GetOrigin()[0] + cos_theta * r.GetOrigin()[2];

        direction[0] = cos_theta * r.GetDirection()[0] - sin_theta * r.GetDirection()[2];
        direction[2] = sin_theta * r.GetDirection()[0] + cos_theta * r.GetDirection()[2];

        Ray rotated_r(origin, direction, r.GetTime());

        if (!object->hit(rotated_r, ray_t, rec)) {
            return false;
        }

        // convert from object to world space
        auto p = rec.p;
        p[0] = cos_theta * rec.p[0] + sin_theta * rec.p[2];
        p[2] = -sin_theta * rec.p[0] + cos_theta * rec.p[2];

        auto normal = rec.normal;
        normal[0] = cos_theta * rec.normal[0] + sin_theta * rec.normal[2];
        normal[2] = -sin_theta * rec.normal[0] + cos_theta * rec.normal[2];

        rec.p = p;
        rec.normal = normal;

        return true;
    }

    aabb bounding_box() const override {
        return bbox;
    }

    void draw(const DrawOptions& options) const override;

private:
    std::shared_ptr<hittable> object;
    double sin_theta;
    double cos_theta;
    Angle angle_;
    aabb bbox;
};

#endif// __HITTABLE_H__
