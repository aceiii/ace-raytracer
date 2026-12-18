#pragma once

#include "solid_colour_texture.hpp"

#include <memory>


class CheckerTexture : public Texture {
public:
  CheckerTexture(double _scale, std::shared_ptr<Texture> _even, std::shared_ptr<Texture> _odd)
    : inv_scale_(1.0 / _scale), even_(_even), odd_(_odd) {}

  CheckerTexture(double _scale, Colour c1, Colour c2)
    : inv_scale_(1.0 / _scale), even_(std::make_shared<SolidColourTexture>(c1)), odd_(std::make_shared<SolidColourTexture>(c2)) {}

  Colour Value(double u, double v, const Point3& p) const override {
    auto x_int = static_cast<int>(std::floor(inv_scale_ * p.x));
    auto y_int = static_cast<int>(std::floor(inv_scale_ * p.y));
    auto z_int = static_cast<int>(std::floor(inv_scale_ * p.z));

    bool is_even = (x_int + y_int + z_int) % 2 == 0;
    return is_even ? even_->Value(u, v, p) : odd_->Value(u, v, p);
  }

private:
  double inv_scale_;
  std::shared_ptr<Texture> even_;
  std::shared_ptr<Texture> odd_;
};
