#pragma once

#include "../core/pixel.hpp"

#include <string>
#include <vector>


class RtwImage {
public:
  RtwImage() = default;
  RtwImage(const std::string& image_filename);
  ~RtwImage() = default;

  bool Load(const std::string& filename);
  int Width() const;
  int Height() const;
  Pixel PixelAt(int x, int y) const;

private:
  std::vector<Pixel> pixels_{};
  int image_width_{0};
  int image_height_{0};

};
