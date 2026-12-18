#pragma once

#include "colour.hpp"
#include "point3.hpp"


class Texture {
public:
  virtual ~Texture() = default;
  virtual Colour value(double u, double v, const Point3& p) const = 0;
};
