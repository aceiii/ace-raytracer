#pragma once

#include <numbers>

struct Angle {
  double degrees;

  Angle& operator=(const int rhs) {
    degrees = static_cast<double>(rhs);
    return *this;
  }

  Angle& operator=(const float rhs) {
    degrees = static_cast<double>(rhs);
    return *this;
  }

  Angle& operator=(const double rhs) {
    degrees = rhs;
    return *this;
  }

  Angle& operator+=(const Angle& rhs) {
    degrees += rhs.degrees;
    return *this;
  }

  Angle& operator-=(const Angle& rhs) {
    degrees -= rhs.degrees;
    return *this;
  }

  Angle& operator*=(const double rhs) {
    degrees *= rhs;
    return *this;
  }

  Angle& operator/=(const double rhs) {
    degrees /= rhs;
    return *this;
  }

  Angle operator+(const Angle& rhs) const {
    return {degrees + rhs.degrees};
  }

  Angle operator-(const Angle& rhs) const {
    return {degrees - rhs.degrees};
  }

  Angle operator-() const {
    return {-degrees};
  }

  Angle operator*(const double rhs) const {
    return {degrees * rhs};
  }

  Angle operator/(const double rhs) const {
    return {degrees / rhs};
  }

  operator float() const {
    return degrees;
  }

  operator double() const {
    return degrees;
  }

  inline static Angle FromRadians(double radians) {
    return {radians * 180.0 / std::numbers::pi};
  }

  inline double ToRadians() const {
    return degrees * std::numbers::pi / 180.0;
  }
};
