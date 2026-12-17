#pragma once

#include "material.hpp"

#include "texture.h"


class diffuse_light : public Material {
public:
    diffuse_light(std::shared_ptr<texture> a) : emit(a) {
      set_colour();
    }

    diffuse_light(Colour c) : emit(std::make_shared<solid_colour>(c)), col(c) {}

    bool Scatter(const Ray& r_in, const HitRecord& rec, Colour& attenuation, Ray& scattered) const override {
      return false;
    }

    Colour Emitted(double u, double v, const Point3& p) const override {
      return emit->value(u, v, p);
    }

    Colour GetColour() const override {
      return col;
    }

private:
    std::shared_ptr<texture> emit;
    Colour col;

    void set_colour() {
      // sample colours from texture to generate a single averaged colour
      int samples = 1000;
      Point3 p(0, 0, 0);
      for (int i = 0; i < samples; i += 1) {
        col = col + emit->value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p);
      }
      col = Colour(
        std::clamp(col.r / static_cast<double>(samples), 0.0, 1.0),
        std::clamp(col.g / static_cast<double>(samples), 0.0, 1.0),
        std::clamp(col.b / static_cast<double>(samples), 0.0, 1.0),
        1.0
      );
    }
};
