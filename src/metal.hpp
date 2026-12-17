#pragma once

#include "material.hpp"


class metal : public Material {
public:
  metal(const Colour& a, double f): albedo(a), fuzz(f < 1 ? f : 1) {};

  bool Scatter(const Ray& r_in, const HitRecord& rec, Colour& attenuation, Ray& scattered) const override {
    auto reflected = Vec3::Reflect(Vec3::UnitVector(r_in.GetDirection()), rec.normal);
    scattered = Ray(rec.p, reflected + fuzz * Vec3::RandomInUnitSphere(), r_in.GetTime());
    attenuation = albedo;
    return Vec3::Dot(scattered.GetDirection(), rec.normal) > 0;
  }

  Colour GetColour() const override {
    return albedo;
  }

private:
  Colour albedo;
  double fuzz;
};
