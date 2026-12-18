#pragma once

#include "solid_colour.hpp"

#include <memory>


class checker_texture : public Texture {
public:
  checker_texture(double _scale, std::shared_ptr<Texture> _even, std::shared_ptr<Texture> _odd)
    : inv_scale(1.0 / _scale), even(_even), odd(_odd) {}

  checker_texture(double _scale, Colour c1, Colour c2)
    : inv_scale(1.0 / _scale), even(std::make_shared<solid_colour>(c1)), odd(std::make_shared<solid_colour>(c2)) {}

  Colour value(double u, double v, const Point3& p) const override {
    auto x_int = static_cast<int>(std::floor(inv_scale * p.x));
    auto y_int = static_cast<int>(std::floor(inv_scale * p.y));
    auto z_int = static_cast<int>(std::floor(inv_scale * p.z));

    bool is_even = (x_int + y_int + z_int) % 2 == 0;
    return is_even ? even->value(u, v, p) : odd->value(u, v, p);
  }

private:
  double inv_scale;
  std::shared_ptr<Texture> even;
  std::shared_ptr<Texture> odd;
};
