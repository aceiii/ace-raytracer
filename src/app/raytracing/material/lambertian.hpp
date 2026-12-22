#pragma once

#include "app/raytracing/material/material.hpp"
#include "app/raytracing/texture/texture.hpp"


class Lambertian : public Material {
public:
  Lambertian(const Colour& a) : albedo_(std::make_shared<SolidColourTexture>(a)), col_(a) {}
  Lambertian(std::shared_ptr<Texture> a) : albedo_(a) {
    // sample colours from texture to generate a single averaged colour
    int samples = 1000;
    Point3 p(0, 0, 0);
    for (int i = 0; i < samples; i += 1) {
      col_ = col_ + albedo_->Value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p);
    }
    col_ = col_ / samples;
  }

  bool Scatter(const Ray& r_in, const HitRecord& rec, Colour &attenuation, Ray& scattered) const override {
    auto scatter_direction = rec.normal + Vec3::RandomInUnitVector();

    // prevent issues when normal and random vector from being opposites otherwise bad happens
    if (scatter_direction.IsNearZero()) {
      scatter_direction = rec.normal;
    }

    scattered = Ray(rec.p, scatter_direction, r_in.GetTime());
    attenuation = albedo_->Value(rec.u, rec.v, rec.p);
    return true;
  }

  Colour GetColour() const override {
    return col_;
  }

private:
  std::shared_ptr<Texture> albedo_;
  Colour col_;
};

