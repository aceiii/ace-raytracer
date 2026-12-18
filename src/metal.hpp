#pragma once

#include "material.hpp"


class Metal : public Material {
public:
  Metal(const Colour& a, double f): albedo_(a), fuzz_(f < 1 ? f : 1) {};

  bool Scatter(const Ray& r_in, const HitRecord& rec, Colour& attenuation, Ray& scattered) const override {
    auto reflected = Vec3::Reflect(Vec3::UnitVector(r_in.GetDirection()), rec.normal);
    scattered = Ray(rec.p, reflected + fuzz_ * Vec3::RandomInUnitSphere(), r_in.GetTime());
    attenuation = albedo_;
    return Vec3::Dot(scattered.GetDirection(), rec.normal) > 0;
  }

  Colour GetColour() const override {
    return albedo_;
  }

private:
  Colour albedo_;
  double fuzz_;
};
