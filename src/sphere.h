#ifndef __SPHERE_H__
#define __SPHERE_H__

#include "point3.hpp"
#include "vec3.hpp"

#include "hittable.h"
#include "aabb.h"


class sphere : public hittable {
public:
    // stationary
    sphere(point3 _center, double _radius, std::shared_ptr<material> _material);

    // moving sphere
    sphere(point3 _center1, point3 _center2, double _radius, std::shared_ptr<material> _material);

    bool hit(const Ray& r, interval ray_t, hit_record& rec) const override;
    aabb bounding_box() const override;
    void draw(const DrawOptions& options) const override;

private:
    point3 center1;
    double radius;
    std::shared_ptr<material> mat;
    bool is_moving;
    Vec3 center_vec;
    aabb bbox;

    inline point3 center(double time) const {
      using namespace utils::vec3;
      return center1 + time * center_vec;
    }

    static void get_sphere_uv(const point3& p, double& u, double& v);
};

#endif// __SPHERE_H__
