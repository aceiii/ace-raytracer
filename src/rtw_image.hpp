#pragma once

#include <string>


class RtwImage {
public:
  RtwImage();
  RtwImage(const char* image_filename);
  ~RtwImage();

  bool Load(const std::string& filename);
  int Width() const;
  int Height() const;
  const unsigned char* PixelDataAt(int x, int y) const;

private:
  unsigned char* data_;
  int image_width_;
  int image_height_;
  int bytes_per_scanline_;

  static int Clamp(int x, int low, int high);
};
