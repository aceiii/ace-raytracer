#pragma once

#include "material.hpp"


class Dieletric : public Material {
public:
  Dieletric(double index_of_refraction) : ir_(index_of_refraction) {}

  bool Scatter(const Ray& r_in, const HitRecord& rec, Colour& attenuation, Ray& scattered) const override {
    attenuation = Colour(1.0, 1.0, 1.0, 1.0);
    double refraction_ratio = rec.front_face ? (1.0 /ir_) : ir_;

    Vec3 unit_direction = Vec3::UnitVector(r_in.GetDirection());
    double cos_theta = fmin(Vec3::Dot(-unit_direction, rec.normal), 1.0);
    double sin_theta = sqrt(1.0 - cos_theta * cos_theta);

    bool cannot_refract = refraction_ratio * sin_theta > 1.0;
    Vec3 direction;

    if (cannot_refract || Reflectance(cos_theta, refraction_ratio) > Random::Shared().NextDouble()) {
      direction = Vec3::Reflect(unit_direction, rec.normal);
    } else {
      direction = Vec3::Refract(unit_direction, rec.normal, refraction_ratio);
    }

    scattered = Ray(rec.p, direction, r_in.GetTime());
    return true;
  }

  Colour GetColour() const override {
    return Colour { 0.5, 0.4, 0.6, 1.0 };
  }

private:
  double ir_; // index of refraction

  static double Reflectance(double cosine, double ref_idx) {
    // use Schlick's approximation for reflectance
    auto r0 = (1 - ref_idx) / (1 + ref_idx);
    r0 = r0 * r0;
    return r0 + (1 - r0) * pow(1 - cosine, 5);
  }
};
