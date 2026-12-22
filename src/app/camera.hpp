#pragma once

#include "app/bitmap.hpp"
#include "app/raytracing/hittable/hittable.hpp"
#include "core/angle.hpp"
#include "core/colour.hpp"
#include "core/vec3.hpp"

#include <atomic>
#include <thread>


struct Chunk {
  int x1;
  int y1;
  int x2;
  int y2;
};

struct Dimensions {
  int width;
  int height;
};

class Camera {
public:
  double  aspect_ratio = 1.0;
  int     image_width = 100;
  int     samples_per_pixel = 10;
  int     max_depth = 10;
  Colour background;

  Angle vfov{90.0};
  Point3 lookfrom = Point3(0, 0, -1); // center_ of Camera
  Point3 lookat = Point3(0, 0, 0); // target
  Vec3 vup = Vec3(0, 1, 0); // Camera-relative "up" GetDirection

  Angle defocus_angle{0.0}; // variation of angle of rays through each pixel
  double focus_dist = 10; // distance from Camera lookfrom to perfect focus

  void Initialize();
  void Render(const Hittable& world, Bitmap& out_bmp, std::stop_token stop);
  void Cancel();
  bool IsRendering() const;
  bool IsComplete() const;
  Dimensions GetImageDimensions() const;

private:
  Colour RayColour(const Ray& r, int depth, const Hittable& world) const;
  Ray GetRay(int i, int j) const;
  Point3 DefocusDiskSample() const;
  Vec3 PixelSampleSquare() const;

  int     image_height_;
  Point3  center_;
  Point3  pixel00_loc_;
  Vec3    pixel_delta_u_;
  Vec3    pixel_delta_v_;
  Vec3    u_, v_, w_; // Camera frame basis vectors
  Vec3    defocus_disk_u_;
  Vec3    defocus_disk_v_;

  std::atomic<bool> stopped_ = true;
  std::atomic<bool> done_ = false;

};
