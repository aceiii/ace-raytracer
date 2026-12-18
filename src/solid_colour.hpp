#pragma once

#include "texture.hpp"


class solid_colour : public Texture {
public:
  solid_colour(Colour c) : colour_value(std::move(c)) {}
  solid_colour(double r, double g, double b) : solid_colour(Colour(r, g, b)) {}

  Colour value(double u, double v, const Point3& p) const override {
    return colour_value;
  }

private:
  Colour colour_value;
};
