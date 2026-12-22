#pragma once

#include "app/perlin.hpp"
#include "app/raytracing/texture/texture.hpp"


class NoiseTexture : public Texture {
public:
  NoiseTexture() {}

  NoiseTexture(double sc) : scale_(sc) {}

  Colour Value(double u, double v, const Point3& p) const override {
    // return colour(1, 1, 1) * 0.5 * (1.0 + noise.noise(scale * p));

    Vec3 s = scale_ * p.ToVec3();
    // return colour(1, 1, 1) * noise.turb(s);
    return Colour{1, 1, 1} * 0.5 * (1 - sin(s.z() + 10 * noise_.Turb(Point3::FromVec3(s))));
  }

private:
  Perlin noise_;
  double scale_ = 1;
};
