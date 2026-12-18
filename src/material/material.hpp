#pragma once

#include "../colour.hpp"
#include "../ray.hpp"
#include "../point3.hpp"


class HitRecord;

class Material {
public:
  virtual ~Material() = default;

  virtual Colour Emitted(double u, double v, const Point3& p) const {
    return {};
  }

  virtual bool Scatter(const Ray& r_in, const HitRecord& rec, Colour &attenuation, Ray& scattered) const = 0;

  // for drawing to viewport
  virtual Colour GetColour() const = 0;
};

