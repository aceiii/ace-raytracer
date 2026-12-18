#pragma once

#include "texture.hpp"

#include "perlin.h"


class noise_texture : public Texture {
public:
  noise_texture() {}

  noise_texture(double sc) : scale(sc) {}

  Colour value(double u, double v, const Point3& p) const override {
    // return colour(1, 1, 1) * 0.5 * (1.0 + noise.noise(scale * p));

    Vec3 s = scale * p.ToVec3();
    // return colour(1, 1, 1) * noise.turb(s);
    return Colour{1, 1, 1} * 0.5 * (1 - sin(s.z() + 10 * noise.turb(Point3::FromVec3(s))));
  }

private:
  perlin noise;
  double scale = 1;
};
