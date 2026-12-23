#pragma once

#include "pixel.hpp"
#include "point3.hpp"
#include "vec3.hpp"


struct Colour {
  double r{};
  double g{};
  double b{};
  double a{};

  static Colour FromVec3(const Vec3& v) {
    return Colour{v.x(), v.y(), v.z()};
  }

  static Colour FromPixel(const Pixel& p) {
    const double scale = 1.0 / 255.0;
    return Colour{p.r * scale, p.g * scale, p.b * scale, p.a * scale};
  }

  static Colour Lerp(const Colour& start, const Colour& end, double between) {
    return Colour{
      ((1.0 - between) * start.r) + (between * end.r),
      ((1.0 - between) * start.g) + (between * end.g),
      ((1.0 - between) * start.b) + (between * end.b),
      ((1.0 - between) * start.a) + (between * end.a)
    };
  }

  inline Point3 ToPoint3() const {
    return Point3{r, g, b};
  }

  inline Vec3 ToVec3() const {
    return Vec3{r, g, b};
  }

  inline Pixel ToPixel() const {
    return Pixel{
      static_cast<uint8_t>(r * 255),
      static_cast<uint8_t>(g * 255),
      static_cast<uint8_t>(b * 255),
      static_cast<uint8_t>(a * 255)
    };
  }

  inline Colour LinearToGamma(double power) const {
    return Colour{
      std::pow(r, 1.0 / power),
      std::pow(g, 1.0 / power),
      std::pow(b, 1.0 / power),
      std::pow(a, 1.0 / power)
    };
  }

  inline Colour GammaToLinear(double power) const {
    return Colour{
      std::pow(r, power),
      std::pow(g, power),
      std::pow(b, power),
      std::pow(a, power)
    };
  }

  inline Colour& operator*=(double scale) {
    r *= scale;
    g *= scale;
    b *= scale;
    a *= scale;
    return *this;
  }

  inline Colour& operator/=(double scale) {
    r /= scale;
    g /= scale;
    b /= scale;
    a /= scale;
    return *this;
  }

  inline Colour operator*(double scale) const {
    return Colour{r * scale, g * scale, b * scale, a * scale};
  }

  inline Colour operator/(double scale) const {
    return Colour{r / scale, g / scale, b / scale, a / scale};
  }

  inline Colour operator+(const Colour& c) const {
    return Colour{r + c.r, g + c.g, b + c.b, a + c.a};
  }

  inline Colour& operator+=(const Colour& c) {
    r += c.r;
    g += c.g;
    b += c.b;
    a += c.a;
    return *this;
  }

  inline Colour operator*(const Colour& c) const {
    return Colour{r * c.r, g * c.g, b * c.b, a * c.a};
  }
};
