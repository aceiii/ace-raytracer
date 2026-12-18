#pragma once

#include "texture.hpp"

#include "rtw_stb_image.h"


class image_texture : public Texture {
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
