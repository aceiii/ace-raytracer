#ifndef __SPHERE_H__
#define __SPHERE_H__

#include "hittable.h"
#include "vec3.h"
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
    vec3 center_vec;
    aabb bbox;

    inline point3 center(double GetTime) const {
        return center1 + GetTime * center_vec;
    }

    static void get_sphere_uv(const point3& p, double& u, double& v);
};

#endif// __SPHERE_H__
