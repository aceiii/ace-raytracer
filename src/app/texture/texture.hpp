#pragma once

#include "../../core/colour.hpp"
#include "../../core/point3.hpp"


class Texture {
public:
  virtual ~Texture() = default;
  virtual Colour Value(double u, double v, const Point3& p) const = 0;
};
