#pragma once

#include "constants.hpp"

#include <algorithm>


class Interval {
public:
  double min, max;

  inline Interval(): min(+constants::kInfinity), max(-constants::kInfinity) {} // Default interval is empty

  inline Interval(double _min, double _max): min(_min), max(_max) {}

  inline Interval(const Interval& a, const Interval& b)
    : min(std::min(a.min, b.min)), max(std::min(a.max, b.max)) {}

  inline bool Contains(double x) const {
    return min <= x && x <= max;
  }

  inline bool Surrounds(double x) const {
    return min < x && x < max;
  }

  inline double Clamp(double x) const {
    if (x < min) {
        return min;
    }
    if (x > max) {
        return max;
    }
    return x;
  }

  inline double Size() const {
    return max - min;
  }

  inline Interval Expand(double delta) const {
    auto padding = delta / 2;
    return Interval(min - padding, max + padding);
  }

  static const Interval kEmpty, kUniverse;
};

inline const Interval Interval::kEmpty = Interval(+constants::kInfinity, -constants::kInfinity);
inline const Interval Interval::kUniverse = Interval(-constants::kInfinity, +constants::kInfinity);

inline Interval operator+(const Interval& ival, double displacement) {
  return Interval(ival.min + displacement, ival.max + displacement);
}

inline Interval operator+(double displacement, const Interval& ival) {
  return ival + displacement;
}
