#include "rtw_image.hpp"

#include <cstdlib>
#include <filesystem>
#include <spdlog/spdlog.h>
#include <stb_image.h>
#include <string>


namespace {
  constexpr int kBytesPerPixel = 3;
}

RtwImage::RtwImage() : data_(nullptr) {}

RtwImage::RtwImage(const char* image_filename) {
  auto filename = std::string(image_filename);
  auto imagedir = getenv("RTW_IMAGES");

  // Hunt for image file in some likely locations
  if (imagedir && Load(std::string(imagedir) + "/" + image_filename)) { return; }
  if (Load(filename)) { return ; }
  if (Load("./images/" + filename)) { return; }
  if (Load("../images/" + filename)) { return; }
  if (Load("../../images/" + filename)) { return; }
  if (Load("../../../images/" + filename)) { return; }
  if (Load("../../../../images/" + filename)) { return; }
  if (Load("../../../../../images/" + filename)) { return; }
  if (Load("../../../../../../images/" + filename)) { return; }

  spdlog::error("Could not load image file '{}'", image_filename);
}

RtwImage::~RtwImage() {
  // STBI_FREE(data);
  free(data_);
}

bool RtwImage::Load(const std::string& filename) {
  auto n = kBytesPerPixel;
  auto filepath = std::filesystem::absolute(filename);
  data_ = stbi_load(filepath.c_str(), &image_width_, &image_height_, &n, kBytesPerPixel);
  bytes_per_scanline_ = image_width_ * kBytesPerPixel;

  if (data_ == nullptr) {
    spdlog::warn("Failed to load file at: {}", filepath.string());
    spdlog::warn("Failure reason: {}", stbi_failure_reason());
    return false;
  }

  spdlog::debug("Loaded file at: {}", filename);
  return true;
}

int RtwImage::Width() const {
  return (data_ == nullptr) ? 0 : image_width_;
}

int RtwImage::Height() const {
  return (data_ == nullptr) ? 0 : image_height_;
}

const unsigned char* RtwImage::PixelDataAt(int x, int y) const {
  // return the address of the 3 bytes of pixel at (x,y) otherwise magenta if no data
  static unsigned char magenta[] = { 255, 0, 255 };
  if (data_ == nullptr) {
    return magenta;
  }

  x = Clamp(x, 0, image_width_);
  y = Clamp(y, 0, image_height_);

  return data_ + (y * bytes_per_scanline_) + (x * kBytesPerPixel);
}

int RtwImage::Clamp(int x, int low, int high) {
  if (x < low) {
    return low;
  }
  if (x < high) {
    return x;
  }
  return high -1;
}
