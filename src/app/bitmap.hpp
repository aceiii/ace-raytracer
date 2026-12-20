#pragma once

#include "../core/pixel.hpp"

#include <span>
#include <string>
#include <vector>


class Bitmap {
public:
  const size_t width;
  const size_t height;

  Bitmap() = delete;
  Bitmap(size_t w, size_t h);
  ~Bitmap() = default;

  Pixel& At(size_t x, size_t y);
  void Write(const std::string& filename) const;
  void Fill(Pixel col);
  void Clear();
  std::span<Pixel> Pixels();

private:
  std::vector<Pixel> data_;

};
