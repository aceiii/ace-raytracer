#include "camera.hpp"
#include "colour.hpp"
#include "constants.hpp"
#include "random.hpp"
#include "vec3.hpp"

#include "colour.h"
#include "hittable.h"
#include "material.h"
#include "bitmap.h"
#include "timing.h"

#include <thread>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/bundled/color.h>


static void WritePixel(Pixel &out, const Colour& col, int samples_per_pixel) {
  static double power = 2.2;

  double scale = 1.0 / samples_per_pixel;

  Colour linear = (col * scale).LinearToGamma(power);

  static const interval intensity(0.0, 0.99999);

  out.r = static_cast<int>(256 * intensity.clamp(linear.r));
  out.g = static_cast<int>(256 * intensity.clamp(linear.g));
  out.b = static_cast<int>(256 * intensity.clamp(linear.b));
  out.a = 255;
}

void Camera::Initialize() {
  using namespace fmt;

  spdlog::info("Initializing Camera:");

  image_height_ = static_cast<int>(image_width / aspect_ratio);
  image_height_ = (image_height_ < 1) ? 1 : image_height_;

  center_ = lookfrom;

  // Camera
  // auto focal_length = (lookfrom - lookat).length();
  auto theta = vfov.ToRadians();
  auto h = tan(theta / 2);
  auto viewport_height = 2 * h * focus_dist;
  auto viewport_width = viewport_height * (static_cast<double>(image_width) / image_height_);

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

void Camera::Render(const hittable& world, tf::Subflow& subflow, bitmap& out_bmp) {
  using namespace fmt;

  timer time;

  spdlog::info("IsRendering scene...");

  stopped_ = false;
  done_ = false;

  std::vector<Chunk> chunks;
  int chunk_size = 32;
  for (int y = 0; y < image_height_; y += chunk_size) {
    for (int x = 0; x < image_width; x += chunk_size) {
      chunks.emplace_back(Chunk{ x, y, std::min(x + chunk_size, image_width), std::min(y + chunk_size, image_height_) });
    }
  }

  Random::Shared().Shuffle(chunks);

  for (auto& curr_chunk : chunks) {
    for (int y = curr_chunk.y1; y < curr_chunk.y2 && !stopped_; y += 1) {
      timer row_time;

      for (int x = curr_chunk.x1; x < curr_chunk.x2 && !stopped_; x += 1) {
        auto task = subflow.emplace([&, x, y, this]() {
          if (stopped_) {
            return;
          }

          Colour col(0, 0, 0);
          for (int sample = 0; sample < samples_per_pixel; sample += 1) {
            Ray r = GetRay(x, y);
            col += RayColour(r, max_depth, world);
          }

          Pixel& px = out_bmp.pixel_at(x, y);

          WritePixel(px, col, samples_per_pixel);
          spdlog::trace("output pixel at ({}, {}) -> ({}, {}, {})", x, y, px.r, px.g, px.b);
        });
      }
    }
  }

  subflow.join();

  if (stopped_) {
    return;
  }

  done_ = true;
  auto diff = time.duration<timer::milliseconds>();
  spdlog::info("IsRendering completed in {}", format(fg(color::aqua), "{:.2f}ms", diff));
}

void Camera::Cancel() {
  stopped_ = true;
  done_ = false;
}

bool Camera::IsRendering() const {
  return !stopped_;
}

bool Camera::IsComplete() const {
  return done_;
}

Dimensions Camera::GetImageDimensions() const {
  return { image_width, image_height_ };
}

Colour Camera::RayColour(const Ray& r, int depth, const hittable& world) const {
  hit_record rec;

  // no more bounces, no more light
  if (depth < 0) {
    return Colour{};
  }

  // if ray hits nothing, return background colour
  if (!world.hit(r, interval(0.001, constants::kInfinity), rec)) {
    return background;
  }

  Ray scattered;
  colour attenuation;
  colour colour_from_emission = rec.mat->emitted(rec.u, rec.v, rec.p);

  if (!rec.mat->scatter(r, rec, attenuation, scattered)) {
    // return colour_from_emission;
    return Colour{colour_from_emission.x(), colour_from_emission.y(), colour_from_emission.z()};
  }

  colour colour_from_scatter = RayColour(scattered, depth-1, world).ToVec3() * attenuation;
  colour result = colour_from_emission + colour_from_scatter;

  return Colour{result.x(), result.y(), result.z()};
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
