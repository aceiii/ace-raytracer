#pragma once

#include "texture.hpp"


class SolidColourTexture : public Texture {
public:
  SolidColourTexture(Colour c) : colour_value_(std::move(c)) {}
  SolidColourTexture(double r, double g, double b) : SolidColourTexture(Colour(r, g, b)) {}

  Colour Value(double u, double v, const Point3& p) const override {
    return colour_value_;
  }

private:
  Colour colour_value_;
};
