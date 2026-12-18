#ifndef __QUAD_H__
#define __QUAD_H__

#include "hittable.hpp"
#include "hittable_list.hpp"
#include "material.hpp"
#include "point3.hpp"
#include "random.hpp"


class quad : public Hittable {
public:
  quad(const Point3& _Q, const Vec3& _u, const Vec3& _v, std::shared_ptr<Material> m)
    : Q(_Q), u(_u), v(_v), mat(m)
  {
    Vec3 n = Vec3::Cross(u, v);
    normal = Vec3::UnitVector(n);
    D = Vec3::Dot(normal, Q.ToVec3());
    w = n / Vec3::Dot(n, n);

    SetBoundingBox();
  }

  virtual void SetBoundingBox() {
    bbox = Aabb(Q, Q + u + v).Pad();
  }

  Aabb BoundingBox() const override {
    return bbox;
  }

  bool Hit(const Ray&r, Interval ray_t, HitRecord& rec) const override {
    auto denom = Vec3::Dot(normal, r.GetDirection());

    // no hit if ray is parallel to plane
    if (fabs(denom) < 1e-8) {
      return false;
    }

    // return false if hit point parameter t is outside of ray interval
    auto t = (D - Vec3::Dot(normal, r.GetOrigin().ToVec3())) / denom;
    if (!ray_t.Contains(t)) {
      return false;
    }

    // determine if hit point lies within planar shape using plane coords
    auto intersection = r.At(t);
    Vec3 planar_hitpt_vector = intersection.ToVec3() - Q.ToVec3();
    auto alpha = Vec3::Dot(w, Vec3::Cross(planar_hitpt_vector, v));
    auto beta = Vec3::Dot(w, Vec3::Cross(u, planar_hitpt_vector));

    if (!is_interior(alpha, beta, rec)) {
      return false;
    }

    rec.t = t;
    rec.p = intersection;
    rec.mat = mat;
    rec.SetFaceNormal(r, normal);

    return true;
  }

  virtual bool is_interior(double a, double b, HitRecord& rec) const {
    // given the point in the plane coordinates, return false if it is outside the
    // primitive, otherwise set the hit record uv coords and return true

    if ((a < 0) || (1 < a) || (b < 0) || (1 < b)) {
      return false;
    }

    rec.u = a;
    rec.v = b;
    return true;
  }

  void Draw(const DrawOptions& options) const override;

private:
  Point3 Q;
  Vec3 u, v;
  std::shared_ptr<Material> mat;
  Aabb bbox;
  Vec3 normal;
  double D;
  Vec3 w;
};


#endif//__QUAD_H__
