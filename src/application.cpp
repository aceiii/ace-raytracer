#include "application.hpp"
#include "bitmap.hpp"
#include "draw_options.hpp"
#include "random.hpp"
#include "raylib_namespaced.hpp"
#include "rlimgui_compat.hpp"
#include "scenes.hpp"
#include "utils.hpp"
#include "material/material.hpp"
#include "hittable/bvh_node.hpp"
#include "hittable/constant_medium.hpp"
#include "hittable/hittable_list.hpp"
#include "hittable/quad.hpp"
#include "hittable/sphere.hpp"
#include "texture/texture.hpp"

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <ranges>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/std.h>
#include <imgui.h>


namespace {
  raylib::Camera3D cam3d;
  raylib::Texture2D renderedTexture;

  float samples;
  float max_depth;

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

  if (!Initialize()) {
    Cleanup();
    return 1;
  }

  while (!raylib::WindowShouldClose()) {
    float dt = raylib::GetFrameTime();
    Update(dt);
    Render();
  }

  Cleanup();
  return 0;
}

bool Application::Initialize() {
  const std::vector<scenes::AvailableScene>& available_scenes = scenes::GetAvailableScenes();

  std::vector<std::string> scene_names;
  scene_names.reserve(available_scenes.size());

  for (const auto& scene : available_scenes) {
    scene_names.push_back(scene.name);
  }

  dropdown_scene_names = fmt::format("{}", fmt::join(scene_names, ";"));

  active_scene_idx = 0;
  LoadScene();

  executor_ = std::make_unique<tf::Executor>(config_.num_threads);

  taskflow_.emplace([this](tf::Subflow& subflow) {
    camera_->lookat = Point3::FromVec3(utils::FromVector3(cam3d.target));
    camera_->lookfrom = Point3::FromVec3(utils::FromVector3(cam3d.position));
    camera_->vup = utils::FromVector3(cam3d.up);
    camera_->vfov = cam3d.fovy;
    camera_->samples_per_pixel = static_cast<int>(samples);
    camera_->max_depth = static_cast<int>(max_depth);
    camera_->Initialize();

    spdlog::info("render started on thread: {}", std::this_thread::get_id());
    camera_->Render(*world_, subflow, *bmp_);
  });

  SetRaylibTraceLogLevel(config_.log_level);

  size_t width = bmp_->width;
  size_t height = bmp_->height;

  raylib::InitWindow(width, height, "Ace Raytracer!");
  raylib::SetTargetFPS(60);

  rlImGuiSetup(true);

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

  raylib::Image imgBlank = raylib::GenImageColor(width, height, raylib::BLANK);
  renderedTexture = raylib::LoadTextureFromImage(imgBlank);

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
    raylib::UpdateCamera(&cam3d, raylib::CAMERA_THIRD_PERSON);
  }

  raylib::UpdateTexture(renderedTexture, bmp_->Pixels().data());
}

void Application::Render() {
  float screen_width = raylib::GetScreenWidth();
  float screen_height = raylib::GetScreenHeight();

  raylib::BeginDrawing();
  raylib::ClearBackground(raylib::BLACK);

  raylib::BeginMode3D(cam3d);

  DrawOptions options = {
      enable_debug,
  };
  world_->Draw(options);
  raylib::EndMode3D();

  raylib::DrawTexture(renderedTexture, 0, 0, raylib::WHITE);

  auto status_text = "Idle";
  auto button_text = "Render";
  if (camera_->IsRendering() && !camera_->IsComplete()) {
      status_text = "IsRendering...";
      button_text = "Cancel IsRendering";
  } else if (camera_->IsComplete()) {
      status_text = "Done";
  }

  float margin = 10;
  float status_bar_height = 20;
  float panel_width = 280;
  float panel_x = screen_width - panel_width - margin;
  float panel_y = margin;
  float panel_height = screen_height - margin -margin - status_bar_height;
  float padding = 16;

  if (show_panel) {
    raylib::DrawRectangle(panel_x, panel_y, panel_width, panel_height , raylib::Fade(raylib::RAYWHITE, 0.8));
    raylib::BeginScissorMode(panel_x, panel_y, panel_width, panel_height);

    float item_x = panel_x + padding;
    float item_y = panel_y + padding;
    float max_item_width = panel_width - padding - padding;

    if (camera_->IsRendering() && !camera_->IsComplete()) {
      raylib::GuiLock();
      raylib::GuiSetState(raylib::STATE_DISABLED);
    }

    item_y += 48;

    raylib::GuiCheckBox(raylib::Rectangle{item_x, item_y, 16.0f, 16.0f }, "Enable Debug Drawing", &enable_debug);
    item_y += 20 + 16;

    raylib::DrawText(raylib::TextFormat("Samples: %.0f", samples), item_x, item_y, 10, raylib::BLACK);
    item_y += 10 + 8;
    raylib::GuiSlider({item_x + 16.0f, item_y, max_item_width - 32.0f, 20.0f}, "1", "10000", &samples, 1, 10000);
    item_y += 20 + 16;
    raylib::DrawText(raylib::TextFormat("Max Depth: %.0f", max_depth), item_x, item_y, 10, raylib::BLACK);
    item_y += 10 + 8;
    raylib::GuiSlider({item_x + 16.0f, item_y, max_item_width - 32.0f, 20.0f}, "1", "80", &max_depth, 1, 80);

    raylib::GuiSetState(raylib::STATE_NORMAL);
    raylib::GuiUnlock();

    if (raylib::GuiButton({panel_x + padding, panel_height - 32.0f, panel_width - 32.0f, 32.0f}, button_text)) {
      spdlog::trace("Render clicked!");

      if (camera_->IsRendering() && !camera_->IsComplete()) {
        camera_->Cancel();
      } else {
        RestartRenderThreads();
      }
    }

    item_y = panel_y + padding;
    if (raylib::GuiDropdownBox({item_x, item_y, max_item_width, 24.0f}, dropdown_scene_names.c_str(), &dropdown_selected_idx, dropdown_active)) {
      dropdown_active = !dropdown_active;

      if (active_scene_idx != dropdown_selected_idx) {
        active_scene_idx = dropdown_selected_idx;
        spdlog::info("Selected scene: {}", active_scene_idx);

        LoadScene();
      }
    }

    raylib::EndScissorMode();
  }

  if (raylib::GuiButton({panel_x + panel_width - 24.0f, panel_y + 4.0f, 20.0f, 20.0f}, show_panel ? "X" : "O")) {
    spdlog::trace("Panel Close Clicked");
    show_panel = !show_panel;
    enable_move = !show_panel && !camera_->IsRendering();
  }

  raylib::GuiStatusBar({0.0f, screen_height - status_bar_height, screen_width, status_bar_height}, status_text);

  raylib::DrawFPS(10, 10);

  RenderInterface();

  raylib::EndDrawing();
}

void Application::RenderInterface() {
  rlImGuiBegin();

  ImGui::ShowDemoWindow();

  rlImGuiEnd();
}

void Application::RestartRenderThreads() {
  bmp_->Clear();
  camera_->Cancel();
  if (future_.valid()) {
    future_.wait();
  }
  future_ = executor_->run(taskflow_);
}

void Application::LoadScene() {
  if (bmp_) {
    bmp_->Clear();
  }

  if (camera_) {
    camera_->Cancel();
  }

  if (future_.valid()) {
    future_.wait();
    future_ = {};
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
  camera_->Cancel();
  if (future_.valid()) {
    future_.wait();
  }

  rlImGuiShutdown();
  raylib::CloseWindow();
}
