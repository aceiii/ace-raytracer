#include "quad.hpp"


Quad::Quad(const Point3& _Q, const Vec3& _u, const Vec3& _v, std::shared_ptr<Material> m)
  : Q_(_Q), u_(_u), v_(_v), mat_(m)
{
  Vec3 n = Vec3::Cross(u_, v_);
  normal_ = Vec3::UnitVector(n);
  D_ = Vec3::Dot(normal_, Q_.ToVec3());
  w_ = n / Vec3::Dot(n, n);

  SetBoundingBox();
}

Aabb Quad::BoundingBox() const {
  return bbox_;
}

bool Quad::Hit(const Ray&r, Interval ray_t, HitRecord& rec) const {
  auto denom = Vec3::Dot(normal_, r.GetDirection());

  // no hit if ray is parallel to plane
  if (std::abs(denom) < 1e-8) {
    return false;
  }

  // return false if hit point parameter t is outside of ray interval
  auto t = (D_ - Vec3::Dot(normal_, r.GetOrigin().ToVec3())) / denom;
  if (!ray_t.Contains(t)) {
    return false;
  }

  // determine if hit point lies within planar shape using plane coords
  auto intersection = r.At(t);
  Vec3 planar_hitpt_vector = intersection.ToVec3() - Q_.ToVec3();
  auto alpha = Vec3::Dot(w_, Vec3::Cross(planar_hitpt_vector, v_));
  auto beta = Vec3::Dot(w_, Vec3::Cross(u_, planar_hitpt_vector));

  if (!IsInterior(alpha, beta, rec)) {
    return false;
  }

  rec.t = t;
  rec.p = intersection;
  rec.mat = mat_;
  rec.SetFaceNormal(r, normal_);

  return true;
}

void Quad::SetBoundingBox() {
  bbox_ = Aabb(Q_, Q_ + u_ + v_).Pad();
}

bool Quad::IsInterior(double a, double b, HitRecord& rec) const {
  // given the point in the plane coordinates, return false if it is outside the
  // primitive, otherwise set the hit record uv coords and return true

  if ((a < 0) || (1 < a) || (b < 0) || (1 < b)) {
    return false;
  }

  rec.u = a;
  rec.v = b;
  return true;
}
