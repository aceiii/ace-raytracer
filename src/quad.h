#ifndef __QUAD_H__
#define __QUAD_H__

#include "point3.hpp"
#include "vec3_utils.hpp"

#include "rtweekend.h"
#include "hittable.h"
#include "hittable_list.h"


class quad : public hittable {
public:
  quad(const point3& _Q, const Vec3& _u, const Vec3& _v, std::shared_ptr<material> m)
    : Q(_Q), u(_u), v(_v), mat(m)
  {
    using namespace utils::vec3;
    auto n = utils::vec3::cross(u, v);
    normal = utils::vec3::unit_vector(n);
    D = utils::vec3::dot(normal, Q);
    w = n / utils::vec3::dot(n, n);

    set_bounding_box();
  }

  virtual void set_bounding_box() {
    using namespace utils::vec3;
    bbox = aabb(Q, Q + u + v).pad();
  }

  aabb bounding_box() const override {
    return bbox;
  }

  bool hit(const Ray&r, interval ray_t, hit_record& rec) const override {
    using namespace utils::vec3;

    auto denom = utils::vec3::dot(normal, r.GetDirection());

    // no hit if ray is parallel to plane
    if (fabs(denom) < 1e-8) {
      return false;
    }

    // return false if hit point parameter t is outside of ray interval
    auto t = (D - utils::vec3::dot(normal, r.GetOrigin())) / denom;
    if (!ray_t.contains(t)) {
      return false;
    }

    // determine if hit point lies within planar shape using plane coords
    auto intersection = r.at(t);
    Vec3 planar_hitpt_vector = intersection - Q;
    auto alpha = utils::vec3::dot(w, utils::vec3::cross(planar_hitpt_vector, v));
    auto beta = utils::vec3::dot(w, utils::vec3::cross(u, planar_hitpt_vector));

    if (!is_interior(alpha, beta, rec)) {
      return false;
    }

    rec.t = t;
    rec.p = intersection;
    rec.mat = mat;
    rec.set_face_normal(r, normal);

    return true;
  }

  virtual bool is_interior(double a, double b, hit_record& rec) const {
    // given the point in the plane coordinates, return false if it is outside the
    // primitive, otherwise set the hit record uv coords and return true

    if ((a < 0) || (1 < a) || (b < 0) || (1 < b)) {
      return false;
    }

    rec.u = a;
    rec.v = b;
    return true;
  }

  void draw(const DrawOptions& options) const override;

private:
  point3 Q;
  Vec3 u, v;
  std::shared_ptr<material> mat;
  aabb bbox;
  Vec3 normal;
  double D;
  Vec3 w;
};

inline std::shared_ptr<hittable_list> box(const point3& a, const point3& b, std::shared_ptr<material> mat) {
  auto sides = std::make_shared<hittable_list>();

  auto min = point3(fmin(a.x(), b.x()), fmin(a.y(), b.y()), fmin(a.z(), b.z()));
  auto max = point3(fmax(a.x(), b.x()), fmax(a.y(), b.y()), fmax(a.z(), b.z()));

  auto dx = Vec3(max.x() - min.x(), 0, 0);
  auto dy = Vec3(0, max.y() - min.y(), 0);
  auto dz = Vec3(0, 0, max.z() - min.z());

  sides->add(std::make_shared<quad>(point3(min.x(), min.y(), max.z()),  dx,  dy, mat)); // front
  sides->add(std::make_shared<quad>(point3(max.x(), min.y(), max.z()), -dz,  dy, mat)); // right
  sides->add(std::make_shared<quad>(point3(max.x(), min.y(), min.z()), -dx,  dy, mat)); // back
  sides->add(std::make_shared<quad>(point3(min.x(), min.y(), min.z()),  dz,  dy, mat)); // left
  sides->add(std::make_shared<quad>(point3(min.x(), max.y(), max.z()),  dx, -dz, mat)); // top
  sides->add(std::make_shared<quad>(point3(min.x(), min.y(), min.z()),  dx,  dz, mat)); // bottom

  return sides;
}

#endif//__QUAD_H__
