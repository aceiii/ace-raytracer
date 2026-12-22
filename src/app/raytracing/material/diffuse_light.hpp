#pragma once

#include "app/raytracing/material/material.hpp"
#include "app/raytracing/texture/solid_colour_texture.hpp"


class DiffuseLight : public Material {
public:
    DiffuseLight(std::shared_ptr<Texture> a) : emit_(a) {
      SetColour();
    }

    DiffuseLight(Colour c) : emit_(std::make_shared<SolidColourTexture>(c)), col_(c) {}

    bool Scatter(const Ray& r_in, const HitRecord& rec, Colour& attenuation, Ray& scattered) const override {
      return false;
    }

    Colour Emitted(double u, double v, const Point3& p) const override {
      return emit_->Value(u, v, p);
    }

    Colour GetColour() const override {
      return col_;
    }

private:
  std::shared_ptr<Texture> emit_;
  Colour col_;

  void SetColour() {
    // sample colours from texture to generate a single averaged colour
    int samples = 1000;
    Point3 p(0, 0, 0);
    for (int i = 0; i < samples; i += 1) {
      col_ = col_ + emit_->Value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p);
    }
    col_ = Colour(
      std::clamp(col_.r / static_cast<double>(samples), 0.0, 1.0),
      std::clamp(col_.g / static_cast<double>(samples), 0.0, 1.0),
      std::clamp(col_.b / static_cast<double>(samples), 0.0, 1.0),
      1.0
    );
  }
};
