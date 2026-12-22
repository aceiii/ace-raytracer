#pragma once

#include "core/pixel.hpp"

#include <string>
#include <vector>


class Image {
public:
  Image() = default;
  Image(const std::string& image_filename);
  ~Image() = default;

  bool Load(const std::string& filename);
  int Width() const;
  int Height() const;
  Pixel PixelAt(int x, int y) const;

private:
  std::vector<Pixel> pixels_{};
  int width_{0};
  int height_{0};

};
