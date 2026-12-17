#pragma once

#include "material.hpp"


class lambertian : public Material {
public:
  lambertian(const Colour& a) : albedo(std::make_shared<solid_colour>(a)), col(a) {}
  lambertian(std::shared_ptr<texture> a) : albedo(a) {
    // sample colours from texture to generate a single averaged colour
    int samples = 1000;
    Point3 p(0, 0, 0);
    for (int i = 0; i < samples; i += 1) {
      col = col + albedo->value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p);
    }
    col = col / samples;
  }

  bool Scatter(const Ray& r_in, const HitRecord& rec, Colour &attenuation, Ray& scattered) const override {
    auto scatter_direction = rec.normal + Vec3::RandomInUnitVector();

    // prevent issues when normal and random vector from being opposites otherwise bad happens
    if (scatter_direction.IsNearZero()) {
      scatter_direction = rec.normal;
    }

    scattered = Ray(rec.p, scatter_direction, r_in.GetTime());
    attenuation = albedo->value(rec.u, rec.v, rec.p);
    return true;
  }

  Colour GetColour() const override {
    return col;
  }

private:
  std::shared_ptr<texture> albedo;
  Colour col;
};

