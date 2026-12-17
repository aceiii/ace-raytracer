#include "hit_record.hpp"


void HitRecord::SetFaceNormal(const Ray& r, const Vec3& outward_normal) {
  // Sets the hit record normal vector
  // NOTE: the parameter `outward_normal` is assumed to have unit length

  front_face = Vec3::Dot(r.GetDirection(), outward_normal) < 0;
  normal = front_face ? outward_normal : -outward_normal;
}
