#pragma once

#include <iostream>


struct Point2 {
  double x{};
  double y{};

  Point2& operator=(const Point2& rhs) = default;


  double& operator[](std::size_t index) {
    switch (index) {
      case 0: return x;
      case 1: return y;
      default: throw std::out_of_range("Index out of bounds");
    }
  }

  const double& operator[](std::size_t index) const {
    switch (index) {
      case 0: return x;
      case 1: return y;
      default: throw std::out_of_range("Index out of bounds");
    }
  }

};

inline std::ostream& operator<<(std::ostream &out, const Point2& p) {
  return out << p.x << ' ' << p.y;
}
