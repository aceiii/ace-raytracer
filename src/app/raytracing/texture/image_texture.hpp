#pragma once

#include "app/image.hpp"
#include "app/raytracing/texture/texture.hpp"
#include "core/pixel.hpp"


class ImageTexture : public Texture {
public:
  ImageTexture(const char* filename) : image_(filename) {}

  Colour Value(double u, double v, const Point3& p) const override {
    // if no texture data return solid cyan for debugging purposes
    if (image_.Height() <= 0) {
      return Colour{0, 1, 1};
    }

    // clamp input to [0,1] x [1,0]
    u = Interval(0, 1).Clamp(u);
    v = 1.0 - Interval(0, 1).Clamp(v); // flip v to image coordinates

    auto i = static_cast<int>(u * image_.Width());
    auto j = static_cast<int>(v * image_.Height());
    Pixel pixel = image_.PixelAt(i, j);

    return Colour::FromPixel(pixel);//.GammaToLinear(2.2);
  }

private:
  Image image_;
};
