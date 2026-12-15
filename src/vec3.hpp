#pragma once

#include <cmath>
#include <iostream>


class Vec3 {
public:
  double e[3] {0, 0, 0};

  Vec3() = default;
  Vec3(double e0, double e1, double e2): e{e0, e1, e2} {}
  Vec3(const Vec3& v) = default;
  ~Vec3() = default;

  inline double x() const { return e[0]; }
  inline double y() const { return e[1]; }
  inline double z() const { return e[2]; }

  inline Vec3 operator-() const { return Vec3(-e[0], -e[1], -e[2]); }
  inline double operator[](int i) const { return e[i]; }
  inline double& operator[](int i) { return e[i]; }

  Vec3& operator+=(const Vec3 &v) {
    e[0] += v.e[0];
    e[1] += v.e[1];
    e[2] += v.e[2];
    return *this;
  }

  Vec3& operator*=(double t) {
    e[0] *= t;
    e[1] *= t;
    e[2] *= t;
    return *this;
  }

  Vec3& operator/=(double t) {
    return *this *= 1/t;
  }

  double GetLength() const {
    return std::sqrt(GetLengthSquared());
  }

  inline double GetLengthSquared() const {
    return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
  }

  inline bool IsNearZero() const {
    auto s = 1e-8;
    return (fabs(e[0]) < s) && (fabs(e[1]) < s) && (fabs(e[2]) < s);
  }

  static double Dot(const Vec3& u, const Vec3& v);
  static Vec3 Cross(const Vec3& u, const Vec3& v);
  static Vec3 UnitVector(const Vec3& v);
  static Vec3 Random();
  static Vec3 Random(double min, double max);
  static Vec3 RandomInUnitDisk();
  static Vec3 RandomInUnitSphere();
  static Vec3 RandomInUnitVector();
  static Vec3 RandomOnHemisphere(const Vec3& normal);
  static Vec3 Reflect(const Vec3& v, const Vec3& n);
  static Vec3 Refract(const Vec3& uv, const Vec3& n, double refraction_ratio);

};

inline std::ostream& operator<<(std::ostream &out, const Vec3& v) {
  return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

inline Vec3 operator+(const Vec3& u, const Vec3& v) {
  return Vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

inline Vec3 operator-(const Vec3& u, const Vec3& v) {
  return Vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

inline Vec3 operator*(const Vec3& u, const Vec3& v) {
  return Vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline Vec3 operator*(double t, const Vec3& v) {
  return Vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

inline Vec3 operator*(const Vec3& v, double t) {
  return t * v;
}

inline Vec3 operator/(const Vec3& v, double t) {
  return (1/t) * v;
}
