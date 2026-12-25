#include "app/raytracing/raytracer.hpp"
#include "app/raytracing/hittable/bvh_node.hpp"
#include "app/utils.hpp"
#include "core/colour.hpp"
#include "core/random.hpp"
#include "core/semaphore_guard.hpp"
#include "core/timer.hpp"

#include <algorithm>
#include <memory>
#include <mutex>
#include <fmt/format.h>
#include <fmt/color.h>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/std.h>



static void WritePixel(Pixel &out, const Colour& col, int samples_per_pixel) {
  static std::mutex write_mutex_;
  static double power = 2.2;

  double scale = 1.0 / samples_per_pixel;

  Colour linear = (col * scale);//.LinearToGamma(power);

  static const Interval intensity(0.0, 0.99999);

  std::lock_guard lock{write_mutex_};

  out.r = static_cast<int>(256 * intensity.Clamp(linear.r));
  out.g = static_cast<int>(256 * intensity.Clamp(linear.g));
  out.b = static_cast<int>(256 * intensity.Clamp(linear.b));
  out.a = 255;
}

bool Raytracer::Initialize(RaytracerConfig config) {
  config_ = config;

  bmp_ = std::make_unique<Bitmap>(config_.screen_width, config_.screen_height);
  camera_ = std::make_unique<Camera>();
  worker_semaphore_ = std::make_unique<std::counting_semaphore<32>>(config.num_threads);

  return true;
}

void Raytracer::Cleanup() {
}

void Raytracer::LoadScene(SceneInfo& scene) {
  bmp_->Clear();

  world_ = std::make_unique<HittableList>(std::make_shared<BvhNode>(scene.world));

  camera_ = std::make_unique<Camera>();
  camera_->aspect_ratio = 16.0 / 9.0;
  camera_->image_width = 1024;
  camera_->samples_per_pixel = 20;
  camera_->max_depth = 5;
  camera_->vfov = scene.vfov;
  camera_->lookfrom = scene.lookfrom;
  camera_->lookat = scene.lookat;
  camera_->vup = scene.vup;
  camera_->defocus_angle = scene.defocus_angle;
  camera_->focus_dist = scene.focus_dist;
  camera_->background = scene.background;
  camera_->Initialize();

  // cam3d.fovy = camera_->vfov;
  // cam3d.position = utils::ToVector3(camera_->lookfrom.ToVec3());
  // cam3d.target = utils::ToVector3(camera_->lookat.ToVec3());
  // cam3d.up = utils::ToVector3(camera_->vup);
  // cam3d.projection = raylib::CAMERA_PERSPECTIVE;

  num_samples = camera_->samples_per_pixel;
  max_depth = camera_->max_depth;
}

void Raytracer::ClearBitmap() {
  bmp_->Clear();
}

void Raytracer::StartRender() {
  if (IsRendering()) {
    StopRender();
  }

  render_thread_ = std::jthread([this](std::stop_token stop) {
    // camera_->lookat = Point3::FromVec3(utils::FromVector3(cam3d.target));
    // camera_->lookfrom = Point3::FromVec3(utils::FromVector3(cam3d.position));
    // camera_->vup = utils::FromVector3(cam3d.up);
    // camera_->vfov = cam3d.fovy;
    camera_->samples_per_pixel = num_samples;
    camera_->max_depth = max_depth;
    camera_->Initialize();
    spdlog::debug("Render with samples={}, max_depth={}", camera_->samples_per_pixel, camera_->max_depth);
    spdlog::info("Render started on thread: {}", std::this_thread::get_id());
    Render(*world_, *bmp_, stop);
    spdlog::info("Thread finished: {}", std::this_thread::get_id());
  });
}

void Raytracer::StopRender() {
  if (render_thread_.joinable()) {
    spdlog::info("Requesting render thread stop");
    render_thread_.request_stop();
    render_thread_.join();
  }
  stopped_ = true;
}

bool Raytracer::IsRendering() const {
  return !stopped_;
}

bool Raytracer::IsComplete() const {
  return done_;
}

Bitmap& Raytracer::GetBitmap() const {
  return *bmp_;
}

void Raytracer::Render(const Hittable& world, Bitmap& out_bmp, std::stop_token parent_stop) {
  using namespace fmt;

  Timer time;

  spdlog::info("IsRendering scene...");

  stopped_ = false;
  done_ = false;

  std::vector<Chunk> chunks;
  int chunk_size = 32;
  int width = static_cast<int>(config_.screen_width);
  int height = static_cast<int>(config_.screen_height);

  for (int y = 0; y < height; y += chunk_size) {
    for (int x = 0; x < width; x += chunk_size) {
      chunks.emplace_back(Chunk{ x, y, std::min(x + chunk_size, width), std::min(y + chunk_size, height) });
    }
  }

  Random::Shared().Shuffle(chunks);

  std::vector<std::jthread> threads;

  for (auto& curr_chunk : chunks) {
    threads.emplace_back([this, &world, &out_bmp](std::stop_token stop, const Chunk& chunk) {
      SemaphoreGuard guard{*worker_semaphore_};

      if (stopped_ || stop.stop_requested()) {
        return;
      }

      Timer timer;

      for (int y = chunk.y1; y < chunk.y2 && !stopped_; ++y) {
        for (int x = chunk.x1; x < chunk.x2 && !stopped_; ++x) {
          Colour col(0, 0, 0);
          for (int sample = 0; sample < num_samples; sample += 1) {
            if (stop.stop_requested()) {
              return;
            }

            // Ray r = camera_->GetRay(x, y);
            // col += camera_->RayColour(r, max_depth, world);

            col += camera_->TraceRay(x, y, max_depth, world);
          }

          Pixel& px = out_bmp.At(x, y);

          WritePixel(px, col, num_samples);
          spdlog::trace("output pixel at ({}, {}) -> ({}, {}, {})", x, y, px.r, px.g, px.b);
        }
      }

      spdlog::debug("Chunk x={},y={} completed in {:04f}s", chunk.x1, chunk.y1, timer.Duration());
    }, curr_chunk);
  }

  std::stop_callback forward_stop(parent_stop, [&threads]() {
    for (auto& t : threads) {
      t.request_stop();
    }
  });

  for (auto& t : threads) {
    t.join();
  }

  if (stopped_) {
    return;
  }

  done_ = true;
  auto diff = time.Duration<Timer::milliseconds>();
  spdlog::info("IsRendering completed in {}", format(fg(color::aqua), "{:.2f}ms", diff));
}

HittableList& Raytracer::GetWorld() const {
  return *world_;
}
