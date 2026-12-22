#include "image.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <spdlog/spdlog.h>
#include <stb_image.h>
#include <string>

namespace fs = std::filesystem;

namespace {
  constexpr int kBytesPerPixel = 3;
}


Image::Image(const std::string& filename) {
  auto imagedir = getenv("RTW_IMAGES");

  // Hunt for image file in some likely locations
  if (imagedir && Load(std::string(imagedir) + "/" + filename)) { return; }
  if (Load(filename)) { return ; }
  if (Load("./images/" + filename)) { return; }
  if (Load("../images/" + filename)) { return; }
  if (Load("../../images/" + filename)) { return; }
  if (Load("../../../images/" + filename)) { return; }
  if (Load("../../../../images/" + filename)) { return; }
  if (Load("../../../../../images/" + filename)) { return; }
  if (Load("../../../../../../images/" + filename)) { return; }

  spdlog::error("Could not load image file '{}'", filename);
}

bool Image::Load(const std::string& filename) {
  int n = kBytesPerPixel;
  fs::path filepath = std::filesystem::absolute(filename);
  unsigned char* buffer = stbi_load(filepath.c_str(), &width_, &height_, &n, kBytesPerPixel);
  if (!buffer) {
    spdlog::warn("Failed to load file at: {}", filepath.string());
    spdlog::warn("Failure reason: {}", stbi_failure_reason());
    pixels_.clear();
    width_ = 0;
    height_ = 0;
    return false;
  }

  spdlog::debug("Loaded file at: {}", filename);

  pixels_.resize(width_ * height_);

  const int bytes_per_scanline_ = width_ * kBytesPerPixel;

  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < height_; ++x) {
      unsigned char* data = buffer + (y * bytes_per_scanline_) + (x * kBytesPerPixel);

      Pixel& px = pixels_[(y * width_) + x];
      px.r = data[0];
      px.g = data[1];
      px.b = data[2];
      px.a = 255;
    }
  }

  stbi_image_free(buffer);

  return true;
}

int Image::Width() const {
  return width_;
}

int Image::Height() const {
  return height_;
}

Pixel Image::PixelAt(int x, int y) const {
  static constexpr Pixel magenta{ 255, 0, 255, 255 };

  if (!width_ || !height_) {
    return magenta;
  }

  return pixels_[(y * width_) + x];
}
