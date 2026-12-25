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
  const int width = 800;
  const int height = 600;

  spdlog::info("Initializing application");

  raytracer_ = std::make_unique<Raytracer>();
  if (!raytracer_->Initialize(RaytracerConfig{
    .screen_width = width,
    .screen_height = height,
    .num_threads = config_.num_threads,
  })) {
    return false;
  }

  interface_ = std::make_unique<Interface>();
  interface_->on_quit = [this](){
    quit_ = true;
  };

  if (!interface_->Initialize(InterfaceConfig{
    .raytracer = raytracer_.get(),
  })) {
    return false;
  }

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
    enable_move = !show_panel && !raytracer_->IsRendering();
    if (enable_move) {
      raytracer_->ClearBitmap();
    }
  }

  if (!raytracer_->IsRendering() && enable_move) {
    // raylib::UpdateCamera(&cam3d, raylib::CAMERA_THIRD_PERSON);
  }

  window_->UpdateTexture(rendered_texture, raytracer_->GetBitmap().Pixels());
}

void Application::Render() {
  window_->RenderToTexture(scene_texture, [this](gfx::IRenderer* renderer) {
    renderer->ClearBackground(Colour{1.0f, 0.0f, 0.0f, 1.0f});
    raylib::BeginMode3D(cam3d);
    raytracer_->GetWorld().Draw(DrawOptions{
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

void Application::LoadScene() {
  if (auto available_scene = scenes::GetSceneByIndex(active_scene_idx)) {
    spdlog::info("Loading scene '{}'", available_scene->name);

    SceneInfo scene = available_scene->build();
    raytracer_->LoadScene(scene);
  }
}

void Application::Cleanup() {
  spdlog::info("Application cleanup...");
  raytracer_->Cleanup();
  interface_->Cleanup();
  window_->Cleanup();
}
