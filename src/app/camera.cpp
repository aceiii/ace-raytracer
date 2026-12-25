#include "app/camera.hpp"
#include "app/raytracing/material/material.hpp"
#include "app/raytracing/hittable/hittable.hpp"
#include "core/constants.hpp"
#include "core/random.hpp"
#include "core/semaphore_guard.hpp"
#include "core/timer.hpp"

#include <memory>
#include <thread>
#include <semaphore>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/bundled/color.h>


void Camera::Initialize() {
  using namespace fmt;

  spdlog::info("Initializing Camera:");

  image_height_ = static_cast<int>(image_width / aspect_ratio);
  image_height_ = (image_height_ < 1) ? 1 : image_height_;

  center_ = lookfrom;

  // Camera
  // auto focal_length = (lookfrom - lookat).length();
  double theta = vfov.ToRadians();
  double h = tan(theta / 2);
  double viewport_height = 2 * h * focus_dist;
  double viewport_width = viewport_height * (static_cast<double>(image_width) / image_height_);

  // calculate basis vectors for Camera
  w_ = Vec3::UnitVector(lookfrom - lookat); // opposite GetDirection of lookat
  u_ = Vec3::UnitVector(Vec3::Cross(vup, w_)); // Camera right vector
  v_ = Vec3::Cross(w_, u_); // Camera up vector

  // Vectors across and down the viewport edges
  Vec3 viewport_u = viewport_width * u_;
  Vec3 viewport_v = viewport_height * -v_; // positive y is up

  // Vectors from pixel to pixel across and down
  pixel_delta_u_ = viewport_u / image_width;
  pixel_delta_v_ = viewport_v / image_height_;

  // Calculate upper left pixel location
  auto viewport_upper_left = center_ - (focus_dist * w_) - viewport_u/2 - viewport_v/2;
  pixel00_loc_ = viewport_upper_left + 0.5 * (pixel_delta_u_ + pixel_delta_v_);

  // Calculate focus disk basis vectors
  auto defocus_radius = focus_dist * tan(defocus_angle.ToRadians() / 2.0);
  defocus_disk_u_ = u_ * defocus_radius;
  defocus_disk_v_ = v_ * defocus_radius;

  spdlog::info("  image Dimensions: {}", format(fg(color::aqua), "{} x {}", image_width, image_height_));
  spdlog::info("  samples per pixel: {}", styled(samples_per_pixel, fg(color::aqua)));
  spdlog::info("  max depth: {}", styled(max_depth, fg(color::aqua)));
}

Dimensions Camera::GetImageDimensions() const {
  return { static_cast<double>(image_width), static_cast<double>(image_height_) };
}

Colour Camera::TraceRay(int x, int y, int depth, const Hittable& world) const {
  return RayColour(GetRay(x, y), max_depth, world);
}

Colour Camera::RayColour(const Ray& r, int depth, const Hittable& world) const {
  HitRecord rec;

  // no more bounces, no more light
  if (depth < 0) {
    return Colour{0, 0, 0, 1.0};
  }

  // if ray hits nothing, return background colour
  if (!world.Hit(r, Interval(0.001, constants::kInfinity), rec)) {
    return background;
  }

  Ray scattered;
  Colour attenuation;
  Colour colour_from_emission = rec.mat->Emitted(rec.u, rec.v, rec.p);

  if (!rec.mat->Scatter(r, rec, attenuation, scattered)) {
    return colour_from_emission;
  }

  Colour colour_from_scatter = RayColour(scattered, depth-1, world) * attenuation;
  return colour_from_emission + colour_from_scatter;
}

Ray Camera::GetRay(int i, int j) const {
  // get randomly sampled Camera ray for pixel at location i,j
  // originate from Camera defocus disk

  auto pixel_center = pixel00_loc_ + (i * pixel_delta_u_) + (j * pixel_delta_v_);
  auto pixel_sample = pixel_center + PixelSampleSquare();

  auto ray_origin = defocus_angle.degrees <= 0 ? center_ : DefocusDiskSample();
  auto ray_direction = pixel_sample - ray_origin;
  auto ray_time = Random::Shared().NextDouble();

  return Ray(ray_origin, ray_direction, ray_time);
}

Point3 Camera::DefocusDiskSample() const {
  // random point within defocus disk
  auto p = Vec3::RandomInUnitDisk();
  return center_ + (p[0] * defocus_disk_u_) + (p[1] * defocus_disk_v_);
}

Vec3 Camera::PixelSampleSquare() const {
  // return random point in square surrounding pixel at GetOrigin
  auto px = -0.5 * Random::Shared().NextDouble();
  auto py = -0.5 * Random::Shared().NextDouble();
  return (px * pixel_delta_u_) + (py * pixel_delta_v_);
}
