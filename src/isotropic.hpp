#pragma once

#include "material.hpp"

#include "texture.h"


class isotropic : public Material {
public:
  isotropic(Colour c) : albedo(std::make_shared<solid_colour>(c)), col(c) {}
  isotropic(std::shared_ptr<texture> a) : albedo(a) {
    // sample colours from texture to generate a single averaged colour
    int samples = 1000;
    Point3 p(0, 0, 0);
    for (int i = 0; i < samples; i += 1) {
        col = col + albedo->value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p);
    }
    col = col / samples;
  }

  bool Scatter(const Ray& r_in, const HitRecord& rec, Colour& attenuation, Ray& scattered) const override {
    scattered = Ray(rec.p, Vec3::RandomInUnitVector(), r_in.GetTime());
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
