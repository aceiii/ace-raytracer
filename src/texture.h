#ifndef __TEXTURE_H__
#define __TEXTURE_H__

#include "colour.hpp"
#include "interval.hpp"
#include "random.hpp"
#include "vec3.hpp"

#include "perlin.h"
#include "rtw_stb_image.h"


class texture {
public:
  virtual ~texture() = default;
  virtual Colour value(double u, double v, const Point3& p) const = 0;
};

class solid_colour : public texture {
public:
  solid_colour(Colour c) : colour_value(std::move(c)) {}
  solid_colour(double r, double g, double b) : solid_colour(Colour(r, g, b)) {}

  Colour value(double u, double v, const Point3& p) const override {
    return colour_value;
  }

private:
  Colour colour_value;
};

class checker_texture : public texture {
public:
  checker_texture(double _scale, std::shared_ptr<texture> _even, std::shared_ptr<texture> _odd)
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
  std::shared_ptr<texture> even;
  std::shared_ptr<texture> odd;
};

class image_texture : public texture {
public:
  image_texture(const char* filename) : image(filename) {}

  Colour value(double u, double v, const Point3& p) const override {
    // if no texture data return solid cyan for debugging purposes
    if (image.height() <= 0) {
      return Colour{0, 1, 1};
    }

    // clamp input to [0,1] x [1,0]
    u = Interval(0, 1).Clamp(u);
    v = 1.0 - Interval(0, 1).Clamp(v); // flip v to image coordinates

    auto i = static_cast<int>(u * image.width());
    auto j = static_cast<int>(v * image.height());
    auto Pixel = image.pixel_data(i, j);

    auto colour_scale = 1.0 / 255.0;
    return Colour{colour_scale * Pixel[0], colour_scale * Pixel[1], colour_scale * Pixel[2]};
  }

private:
  rtw_image image;
};

class noise_texture : public texture {
public:
  noise_texture() {}

  noise_texture(double sc) : scale(sc) {}

  Colour value(double u, double v, const Point3& p) const override {
    // return colour(1, 1, 1) * 0.5 * (1.0 + noise.noise(scale * p));

    Vec3 s = scale * p.ToVec3();
    // return colour(1, 1, 1) * noise.turb(s);
    return Colour{1, 1, 1} * 0.5 * (1 - sin(s.z() + 10 * noise.turb(Point3::FromVec3(s))));
  }

private:
  perlin noise;
  double scale = 1;
};


#endif//__TEXTURE_H__
