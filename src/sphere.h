#ifndef __SPHERE_H__
#define __SPHERE_H__

#include "aabb.hpp"
#include "point3.hpp"
#include "vec3.hpp"

#include "hittable.h"


class sphere : public hittable {
public:
    // stationary
    sphere(Point3 _center, double _radius, std::shared_ptr<material> _material);

    // moving sphere
    sphere(Point3 _center1, Point3 _center2, double _radius, std::shared_ptr<material> _material);

    bool hit(const Ray& r, Interval ray_t, hit_record& rec) const override;
    Aabb bounding_box() const override;
    void draw(const DrawOptions& options) const override;

private:
    Point3 center1;
    double radius;
    std::shared_ptr<material> mat;
    bool is_moving;
    Vec3 center_vec;
    Aabb bbox;

    inline Point3 center(double time) const {
      return center1 + time * center_vec;
    }

    static void get_sphere_uv(const Point3& p, double& u, double& v);
};

#endif// __SPHERE_H__
