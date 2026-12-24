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
#include "gfx/raylib_window.hpp"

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

  gfx::ResourceHandle rendered_texture;
  gfx::ResourceHandle scene_texture;
  gfx::ResourceHandle block_texture;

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

  interface_ = std::make_unique<Interface>();
  interface_->on_quit = [this](){
    quit_ = true;
  };

  if (!interface_->Initialize()) {
    return false;
  }

  const int width = 800;
  const int height = 600;

  window_ = std::make_unique<gfx::RaylibWindow>();
  window_->SetLogLevel(config_.log_level);
  window_->Initialize(width, height, "Ace Raytracer!");

  rendered_texture = window_->CreateTexture(width, height);
  scene_texture = window_->CreateRenderTexture(width, height);
  block_texture = window_->LoadTexture("images/block.png");

  const std::vector<scenes::AvailableScene>& available_scenes = scenes::GetAvailableScenes();

  std::vector<std::string> scene_names;
  scene_names.reserve(available_scenes.size());

  for (const auto& scene : available_scenes) {
    scene_names.push_back(scene.name);
  }

  dropdown_scene_names = fmt::format("{}", fmt::join(scene_names, ";"));

  active_scene_idx = 0;
  LoadScene();

  return true;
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
    // raylib::UpdateCamera(&cam3d, raylib::CAMERA_THIRD_PERSON);
  }

  window_->UpdateTexture(rendered_texture, bmp_->Pixels());
}

void Application::Render() {
  window_->RenderToTexture(scene_texture, [this](gfx::IRenderer* renderer) {
    renderer->ClearBackground(Colour{1.0f, 0.0f, 0.0f, 1.0f});
    raylib::BeginMode3D(cam3d);
    world_->Draw(DrawOptions{
      .enable_debug = enable_debug,
    });
    raylib::EndMode3D();
  });

  window_->Render([this](gfx::IRenderer* renderer) {
    Dimensions dims = renderer->GetWindowDimensions();
    renderer->ClearBackground({ 0, 0, 0, 0 });
    renderer->DrawTextureAdvanced(block_texture, Rectangle{ 0, 0, dims.width, dims.height }, Rectangle{ 0, 0, dims.width, dims.height }, Point2{ 0, 0 }, Angle{ 0.0 }, Colour{ 0.5, 0.5, 0.5, 1.0 });
    renderer->DrawTexture(scene_texture);
    renderer->DrawTexture(rendered_texture);
    interface_->Render();
  });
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
  StopRenderThreads();
  interface_->Cleanup();
  window_->Cleanup();
}
