#pragma once

#include "vec3.hpp"


class Point3 {
public:
  double x{};
  double y{};
  double z{};

  Point3(double x = 0.0, double y = 0.0, double z = 0.0)
    : x{x}, y{y}, z{z}
  {}

  Point3(const Point3&) = default;
  ~Point3() = default;

  Point3(const Vec3& v)
    : x{v.e[0]}, y{v.e[1]}, z{v.e[2]}
  {}

  inline Vec3 ToVec3() const {
    return Vec3{x, y, z};
  }

  Point3& operator=(const Point3& rhs) = default;

  Point3& operator+=(const Vec3& rhs) {
    x += rhs.x();
    y += rhs.y();
    z += rhs.z();
    return *this;
  }

  double& operator[](std::size_t index) {
    switch (index) {
      case 0: return x;
      case 1: return y;
      case 2: return z;
      default: throw std::out_of_range("Index out of bounds");
    }
  }

  const double& operator[](std::size_t index) const {
    switch (index) {
      case 0: return x;
      case 1: return y;
      case 2: return z;
      default: throw std::out_of_range("Index out of bounds");
    }
  }

};

inline std::ostream& operator<<(std::ostream &out, const Point3& p) {
  return out << p.x << ' ' << p.y << ' ' << p.z;
}

inline Point3 operator+(const Point3& p, const Vec3& v) {
  return Point3(p.x + v.e[0], p.y + v.e[1], p.z + v.e[2]);
}

inline Point3 operator*(const Point3& p, const Vec3& v) {
  return Point3{p.x * v.e[0], p.y * v.e[1], p.z * v.e[2]};
}

inline Vec3 operator-(const Point3& p1, const Point3& p2) {
  return Vec3{p1.x - p2.x, p1.y - p2.y, p1.z - p2.z};
}

inline Point3 operator-(const Point3& p, const Vec3& v) {
  return Point3{p.x - v.e[0], p.y - v.e[1], p.z - v.e[2]};
}
