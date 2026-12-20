#include "bitmap.hpp"
#include "../core/timer.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/fmt/bundled/color.h>
#include <stb_image_write.h>


Bitmap::Bitmap(size_t w, size_t h): width(w), height(h) {
  data_.resize(width * height);
}

Pixel& Bitmap::At(size_t x, size_t y) {
  return data_[(y * width) + x];
}

void Bitmap::Write(const std::string& filename) const {
  using namespace fmt;

  spdlog::info("Writing bitmap to file: {}", styled(filename, fg(color(color::aqua))));

  const int channels = 4;
  Timer time;

  auto img = stbi_write_png(filename.c_str(), width, height, channels, data_.data(), channels * width);
  if (!img) {
      spdlog::error("Failed to write file");
  } else {
      auto diff = time.Duration<Timer::milliseconds>();
      spdlog::info("Write to file IsComplete. Took {}", format(fg(color::aqua), "{:.2f}ms", diff));
  }
}

void Bitmap::Fill(Pixel col) {
  spdlog::info("Filling bitmap with color: ({}, {}, {}, {})", col.r, col.g, col.b, col.a);
  for (int y = 0; y < height; y += 1) {
    for (int x = 0; x < width; x += 1) {
      data_[(width * y) + x] = col;
    }
  }
}

void Bitmap::Clear() {
  spdlog::info("Clearing bitmap...");
  for (int y = 0; y < height; y += 1) {
    for (int x = 0; x < width; x += 1) {
      data_[(width * y) + x] = Pixel { 0, 0, 0, 0 };
    }
  }
}

std::span<Pixel> Bitmap::Pixels() {
  return data_;
}
