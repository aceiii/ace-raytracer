#include "app/application.hpp"
#include "app/bitmap.hpp"
#include "app/draw_options.hpp"
#include "app/scenes.hpp"
#include "app/utils.hpp"
#include "app/raytracing/material/material.hpp"
#include "app/raytracing/hittable/bvh_node.hpp"
#include "app/raytracing/hittable/constant_medium.hpp"
#include "app/raytracing/hittable/hittable_list.hpp"
#include "app/raytracing/hittable/quad.hpp"
#include "app/raytracing/hittable/sphere.hpp"
#include "app/raytracing/texture/texture.hpp"
#include "app/ui/applog_sink.hpp"
#include "core/random.hpp"
#include "core/scope_guard.hpp"
#include "extern/raylib_namespaced.hpp"

#include <chrono>
#include <fmt/format.h>
#include <fmt/ranges.h>
#include <ranges>
#include <regex>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/std.h>
#include <spdlog/logger.h>
#include <spdlog/sinks/callback_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>


namespace {
  raylib::Camera3D cam3d;
  raylib::Texture2D renderedTexture;

  int samples;
  int max_depth;

  bool show_panel = true;
  bool enable_move = false;
  bool enable_debug = false;

  std::string dropdown_scene_names;
  int active_scene_idx = 0;
  int dropdown_selected_idx = 0;
  bool dropdown_active = 0;

}

static void SetRaylibTraceLogLevel(const std::string& level) {
  if (level == "trace") {
    raylib::SetTraceLogLevel(raylib::LOG_TRACE);
  } else if (level == "debug") {
    raylib::SetTraceLogLevel(raylib::LOG_DEBUG);
  } else if (level == "info") {
    raylib::SetTraceLogLevel(raylib::LOG_INFO);
  } else if (level == "warn") {
    raylib::SetTraceLogLevel(raylib::LOG_WARNING);
  } else if (level == "err") {
    raylib::SetTraceLogLevel(raylib::LOG_ERROR);
  } else if (level == "off") {
    raylib::SetTraceLogLevel(raylib::LOG_NONE);
  } else {
    fmt::print("Invalid log: {}", level);
  }
}

int Application::Run(args::Config config) {
  config_ = std::move(config);

  ScopeGuard guard{[this]() {
    Cleanup();
  }};

  if (!Initialize()) {
    return 1;
  }

  while (!raylib::WindowShouldClose() && !quit_) {
    float dt = raylib::GetFrameTime();
    Update(dt);
    Render();
  }

  return 0;
}

bool Application::Initialize() {
  spdlog::info("Initializing application");

  // auto level = spdlog::get_level();
  // auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
  // auto applog_sink = std::make_shared<AppLogSink>(app_log_);

  // std::vector<spdlog::sink_ptr> sinks;
  // sinks.push_back(console_sink);
  // sinks.push_back(applog_sink);

  // auto logger = std::make_shared<spdlog::logger>("", sinks.begin(), sinks.end());
  // logger->set_level(level);

  // spdlog::set_default_logger(logger);

  const std::vector<scenes::AvailableScene>& available_scenes = scenes::GetAvailableScenes();

  std::vector<std::string> scene_names;
  scene_names.reserve(available_scenes.size());

  for (const auto& scene : available_scenes) {
    scene_names.push_back(scene.name);
  }

  dropdown_scene_names = fmt::format("{}", fmt::join(scene_names, ";"));

  active_scene_idx = 0;
  LoadScene();

  SetRaylibTraceLogLevel(config_.log_level);

  size_t width = bmp_->width;
  size_t height = bmp_->height;

  raylib::SetConfigFlags(raylib::FLAG_WINDOW_RESIZABLE);
  raylib::SetWindowMinSize(480, 320);
  raylib::InitWindow(width, height, "Ace Raytracer!");
  raylib::SetTargetFPS(60);
  raylib::SetExitKey(raylib::KEY_NULL);

  raylib::Image imgBlank = raylib::GenImageColor(width, height, raylib::BLANK);
  renderedTexture = raylib::LoadTextureFromImage(imgBlank);

  interface_ = std::make_unique<Interface>();
  return interface_->Initialize();
}

void Application::Update(float dt) {
  if (raylib::IsKeyPressed(raylib::KEY_SPACE)) {
    show_panel = !show_panel;
    enable_move = !show_panel && !camera_->IsRendering();
    if (enable_move) {
      bmp_->Clear();
    }
  }

  if (!camera_->IsRendering() && enable_move) {
    raylib::UpdateCamera(&cam3d, raylib::CAMERA_THIRD_PERSON);
  }

  raylib::UpdateTexture(renderedTexture, bmp_->Pixels().data());
}

void Application::Render() {
  raylib::BeginDrawing();
  raylib::ClearBackground(raylib::BLACK);

  raylib::BeginMode3D(cam3d);
  world_->Draw(DrawOptions{
    .enable_debug = enable_debug,
  });
  raylib::EndMode3D();

  raylib::DrawTexture(renderedTexture, 0, 0, raylib::WHITE);

  interface_->Render();

  raylib::EndDrawing();
}

void Application::StopRenderThreads() {
  camera_->Cancel();

  if (render_thread_.joinable()) {
    spdlog::info("Requesting render thread stop");
    render_thread_.request_stop();
    render_thread_.join();
  }
}

void Application::RestartRenderThreads() {
  bmp_->Clear();
  camera_->Cancel();

  if (render_thread_.joinable()) {
    spdlog::info("Requesting render thread stop");
    render_thread_.request_stop();
    render_thread_.join();
  }

  render_thread_ = std::jthread([this](std::stop_token stop) {
    camera_->lookat = Point3::FromVec3(utils::FromVector3(cam3d.target));
    camera_->lookfrom = Point3::FromVec3(utils::FromVector3(cam3d.position));
    camera_->vup = utils::FromVector3(cam3d.up);
    camera_->vfov = cam3d.fovy;
    camera_->samples_per_pixel = samples;
    camera_->max_depth = max_depth;
    camera_->Initialize();

    spdlog::debug("Render with samples={}, max_depth={}", camera_->samples_per_pixel, camera_->max_depth);

    spdlog::info("Render started on thread: {}", std::this_thread::get_id());
    camera_->Render(*world_, *bmp_, stop);

    spdlog::info("Thread finished: {}", std::this_thread::get_id());
  });
}

void Application::LoadScene() {
  if (bmp_) {
    bmp_->Clear();
  }

  if (camera_) {
    camera_->Cancel();
  }

  if (auto available_scene = scenes::GetSceneByIndex(active_scene_idx)) {
    spdlog::info("Loading scene '{}'", available_scene->name);

    SceneInfo scene = available_scene->build();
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

    Dimensions dims = camera_->GetImageDimensions();
    bmp_ = std::make_unique<Bitmap>(dims.width, dims.height);

    cam3d.fovy = camera_->vfov;
    cam3d.position = utils::ToVector3(camera_->lookfrom.ToVec3());
    cam3d.target = utils::ToVector3(camera_->lookat.ToVec3());
    cam3d.up = utils::ToVector3(camera_->vup);
    cam3d.projection = raylib::CAMERA_PERSPECTIVE;

    samples = camera_->samples_per_pixel;
    max_depth = camera_->max_depth;
  }
}

void Application::Cleanup() {
  spdlog::info("Application cleanup...");
  interface_->Cleanup();
  StopRenderThreads();
  raylib::CloseWindow();
}
