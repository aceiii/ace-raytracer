#include "application.hpp"
#include "draw_options.hpp"
#include "raylib.hpp"
#include "scenes.hpp"
#include "utils.hpp"

#include "bitmap.h"
#include "bvh.h"
#include "constant_medium.h"
#include "hittable_list.h"
#include "material.h"
#include "quad.h"
#include "rtweekend.h"
#include "sphere.h"
#include "texture.h"


namespace {
  tf::Taskflow taskflow;
  tf::Future<void> future;

  raylib::Camera3D cam3d;
  raylib::Texture2D renderedTexture;

  float samples;
  float max_depth;

  bool show_panel = true;
  bool enable_move = false;
  bool enable_debug = false;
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
    return 1;
  }

  while (!raylib::WindowShouldClose()) {
    float dt = raylib::GetFrameTime();
    Update(dt);
    Render();
  }

  camera_->Cancel();
  if (future.valid()) {
    future.wait();
  }
  raylib::CloseWindow();

  return 0;
}

bool Application::Initialize() {
  auto scene = scene::GetAvailableScenes()[0].build();
  world_ = std::make_unique<hittable_list>(std::make_shared<bvh_node>(scene.world));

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

  auto dims = camera_->GetImageDimensions();
  bmp_ = std::make_unique<bitmap>(dims.width, dims.height);

  executor_ = std::make_unique<tf::Executor>(config_.num_threads);

  taskflow.emplace([this](tf::Subflow& subflow) {
    camera_->lookat = utils::FromVector3(cam3d.target);
    camera_->lookfrom = utils::FromVector3(cam3d.position);
    camera_->vup = utils::FromVector3(cam3d.up);
    camera_->vfov = cam3d.fovy;
    camera_->samples_per_pixel = (int)samples;
    camera_->max_depth = (int)max_depth;
    camera_->Initialize();
    camera_->Render(*world_, subflow, *bmp_);
  });

  SetRaylibTraceLogLevel(config_.log_level);

  raylib::InitWindow(dims.width, dims.height, "Ace Raytracer!");
  raylib::SetExitKey(raylib::KEY_ESCAPE);

  raylib::Image imgBlank = raylib::GenImageColor(dims.width, dims.height, raylib::BLANK);
  renderedTexture = raylib::LoadTextureFromImage(imgBlank);

  cam3d.fovy = camera_->vfov;
  cam3d.position = utils::ToVector3(camera_->lookfrom);
  cam3d.target = utils::ToVector3(camera_->lookat);
  cam3d.up = utils::ToVector3(camera_->vup);
  cam3d.projection = raylib::CAMERA_PERSPECTIVE;

  samples = camera_->samples_per_pixel;
  max_depth = camera_->max_depth;

  raylib::SetTargetFPS(60);

  return true;
}

void Application::Update(float dt) {
  if (raylib::IsKeyPressed(raylib::KEY_SPACE)) {
    show_panel = !show_panel;
    enable_move = !show_panel && !camera_->IsRendering();
  }

  if (!camera_->IsRendering() && enable_move) {
    raylib::UpdateCamera(&cam3d, raylib::CAMERA_THIRD_PERSON);
  }

  raylib::UpdateTexture(renderedTexture, bmp_->data);
}

void Application::Render() {
  auto restart_render = [&, this]() {
    bmp_->clear();
    camera_->Cancel();
    if (future.valid()) {
      future.wait();
    }
    future = executor_->run(taskflow);
  };

  float screen_width = raylib::GetScreenWidth();
  float screen_height = raylib::GetScreenHeight();

  raylib::BeginDrawing();
  raylib::ClearBackground(raylib::BLACK);

  BeginMode3D(cam3d);

  DrawOptions options = {
      enable_debug,
  };
  world_->draw(options);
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

  int margin = 10;
  int status_bar_height = 20;
  int panel_width = 280;
  int panel_x = screen_width - panel_width - margin;
  int panel_y = margin;
  int panel_height = screen_height - margin -margin - status_bar_height;
  int padding = 16;

  if (show_panel) {
    raylib::DrawRectangle(panel_x, panel_y, panel_width, panel_height , raylib::Fade(raylib::RAYWHITE, 0.8));
    raylib::BeginScissorMode(panel_x, panel_y, panel_width, panel_height);

    int item_x = panel_x + padding;
    int item_y = panel_y + padding;
    int max_item_width = panel_width - padding - padding;

    if (camera_->IsRendering() && !camera_->IsComplete()) {
      raylib::GuiLock();
      raylib::GuiSetState(raylib::STATE_DISABLED);
    }

    raylib::GuiCheckBox(raylib::Rectangle{ static_cast<float>(item_x), static_cast<float>(item_y), 16, 16 }, "Enable Debug Drawing", &enable_debug);
    item_y += 20 + 16;

    raylib::DrawText(raylib::TextFormat("Samples: %d", (int)samples), item_x, item_y, 10, raylib::BLACK);
    item_y += 10 + 8;
    raylib::GuiSlider({ (float)item_x + 16, (float)item_y, (float)max_item_width - 32, 20 }, "1", "10000", (float*)&samples, 1, 10000);
    item_y += 20 + 16;
    raylib::DrawText(raylib::TextFormat("Max Depth: %d", (int)max_depth), item_x, item_y, 10, raylib::BLACK);
    item_y += 10 + 8;
    raylib::GuiSlider({ (float)item_x + 16, (float)item_y, (float)max_item_width - 32, 20 }, "1", "80", (float*)&max_depth, 1, 80);

    raylib::GuiSetState(raylib::STATE_NORMAL);
    raylib::GuiUnlock();

    if (raylib::GuiButton({ (float)panel_x + padding, (float)panel_height - 32, (float)panel_width - 32, 32 }, button_text)) {
      spdlog::trace("Render clicked!");

      if (camera_->IsRendering() && !camera_->IsComplete()) {
        camera_->Cancel();
      } else {
        restart_render();
      }
    }

    raylib::EndScissorMode();
  }

  if (raylib::GuiButton({ (float)panel_x + panel_width - 20 - 4, (float)panel_y + 4, 20, 20 }, show_panel ? "X" : "O")) {
    spdlog::trace("Panel Close Clicked");
    show_panel = !show_panel;
    enable_move = !show_panel && !camera_->IsRendering();
  }

  raylib::GuiStatusBar({ 0, screen_height - status_bar_height, screen_width, (float)status_bar_height }, status_text);

  static int selected_idx = 0;
  static bool active = 0;
  if (raylib::GuiDropdownBox({20, 20, 256, 40}, "Hello world; Foo bar;Blah blah blah", &selected_idx, active)) {
    active = !active;
  }

  raylib::DrawFPS(10, 10);

  raylib::EndDrawing();
}
