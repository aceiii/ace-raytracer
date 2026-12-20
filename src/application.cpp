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

#include <chrono>
#include <fmt/format.h>
#include <fmt/ranges.h>
#include <ranges>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/std.h>
#include <imgui.h>
#include <imgui_internal.h>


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

  if (!Initialize()) {
    Cleanup();
    return 1;
  }

  while (!raylib::WindowShouldClose() && !quit_) {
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

  // executor_ = std::make_unique<tf::Executor>(config_.num_threads);

  // taskflow_.emplace([this](tf::Subflow& subflow) {
  //   camera_->lookat = Point3::FromVec3(utils::FromVector3(cam3d.target));
  //   camera_->lookfrom = Point3::FromVec3(utils::FromVector3(cam3d.position));
  //   camera_->vup = utils::FromVector3(cam3d.up);
  //   camera_->vfov = cam3d.fovy;
  //   camera_->samples_per_pixel = samples;
  //   camera_->max_depth = max_depth;
  //   camera_->Initialize();

  //   spdlog::info("render started on thread: {}", std::this_thread::get_id());
  //   camera_->Render(*world_, subflow, *bmp_);
  // });

  SetRaylibTraceLogLevel(config_.log_level);

  size_t width = bmp_->width;
  size_t height = bmp_->height;

  raylib::SetConfigFlags(raylib::FLAG_WINDOW_RESIZABLE);
  raylib::SetWindowMinSize(480, 320);
  raylib::InitWindow(width, height, "Ace Raytracer!");
  raylib::SetTargetFPS(60);
  raylib::SetExitKey(raylib::KEY_NULL);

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

  RenderInterface();

  raylib::EndDrawing();
}

void Application::RenderInterface() {
  static bool show_demo_window{false};
  static bool show_console_logs{false};
  static bool show_render_options{true};
  static bool show_scene_graph{true};

  rlImGuiBegin();

  ImGuiViewport* viewport = ImGui::GetMainViewport();
  float height = ImGui::GetFrameHeight();

  if (ImGui::BeginViewportSideBar("##MainStatusBar", viewport, ImGuiDir_Down, height, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_MenuBar)) {
      if (ImGui::BeginMenuBar()) {

          std::string_view status_text = "Idle";
          std::string_view button_text = "Render";
          if (camera_->IsRendering() && !camera_->IsComplete()) {
              status_text = "IsRendering...";
              button_text = "Cancel IsRendering";
          } else if (camera_->IsComplete()) {
              status_text = "Done";
          }

          ImGui::Text("%s", status_text.data());

          std::string rightText = fmt::format("FPS: {}", raylib::GetFPS());
          float textWidth = ImGui::CalcTextSize(rightText.c_str()).x;
          ImGui::SetCursorPosX(ImGui::GetWindowWidth() - textWidth - ImGui::GetStyle().ItemSpacing.x);
          ImGui::Text("%s", rightText.c_str());

          ImGui::EndMenuBar();
      }
      ImGui::End();
  }

  ImGuiID dockspace_id = ImGui::DockSpaceOverViewport(0, viewport, ImGuiDockNodeFlags_PassthruCentralNode);

  static bool init_dockspace{false};
  if (!init_dockspace) {
    init_dockspace = true;

    ImGui::DockBuilderRemoveNode(dockspace_id);
    ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(dockspace_id, ImGui::GetMainViewport()->Size);

    ImGuiID main = dockspace_id;
    ImGuiID right = ImGui::DockBuilderSplitNode(main, ImGuiDir_Right, 0.2f, nullptr, &main);
    ImGuiID bottom = ImGui::DockBuilderSplitNode(main, ImGuiDir_Down, 0.32f, nullptr, &main);
    ImGuiID left = ImGui::DockBuilderSplitNode(main, ImGuiDir_Left, 0.2f, nullptr, &main);

    ImGui::DockBuilderDockWindow("Main", main);
    ImGui::DockBuilderDockWindow("Console Logs", bottom);
    ImGui::DockBuilderDockWindow("Scene Graph", left);
    ImGui::DockBuilderDockWindow("Render Options", right);
    ImGui::DockBuilderFinish(dockspace_id);
  }

  ImGuiKeyChord quit_chord = ImGuiMod_Ctrl | ImGuiKey_Q;

  if (ImGui::Shortcut(quit_chord, ImGuiInputFlags_RouteGlobal)) {
    quit_ = true;
  }

  if (ImGui::BeginMainMenuBar()) {
    if (ImGui::BeginMenu("File")) {
      if (ImGui::MenuItem("Quit", ImGui::GetKeyChordName(quit_chord))) {
        quit_ = true;
      }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Window")) {
      ImGui::MenuItem("Demo", nullptr, &show_demo_window);
      ImGui::Separator();
      ImGui::MenuItem("Console Logs", nullptr, &show_console_logs);
      ImGui::MenuItem("Render Options", nullptr, &show_render_options);
      ImGui::MenuItem("Scene Graph", nullptr, &show_scene_graph);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Help")) {
      ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
  }

  if (show_demo_window) {
    ImGui::ShowDemoWindow(&show_demo_window);
  }

  if (show_console_logs) {
    if (ImGui::Begin("Logs", &show_console_logs, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar)) {
      app_log_.Draw();
    }
    ImGui::End();
  }

  if (show_render_options) {
    if (ImGui::Begin("Render Options", &show_render_options)) {
      ImGui::DragInt("Samples", &samples, 1.0f, 1, 1000, "%d", ImGuiSliderFlags_AlwaysClamp);
      ImGui::DragInt("Max Depth", &max_depth, 1.0f, 1, 100, "%d", ImGuiSliderFlags_AlwaysClamp);
      ImGui::NewLine();

      if (camera_->IsRendering() && !camera_->IsComplete()) {
        if (ImGui::Button("Cancel Render", ImVec2(-FLT_MIN, 0.0f))) {
          StopRenderThreads();
        }
      } else {
        if (ImGui::Button("Render", ImVec2(-FLT_MIN, 0.0f))) {
          RestartRenderThreads();
        }
      }
    }
    ImGui::End();
  }

  if (show_scene_graph) {
    if (ImGui::Begin("Scene Graph", &show_scene_graph)) {
      ImGui::Text("Nothing to see yet...");
    }
    ImGui::End();
  }

  rlImGuiEnd();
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

    // using namespace std::chrono_literals;

  //   for (int i = 0; i < 20; ++i) {
  //     if (stop.stop_requested()) {
  //       spdlog::info("Stopping thread: {}", std::this_thread::get_id());
  //       return;
  //     }


  //     spdlog::info("Hello, from render thread: {}", std::this_thread::get_id());
  //     std::this_thread::sleep_for(200ms);
  //   }

    spdlog::info("Thread finished: {}", std::this_thread::get_id());
  });

  // if (future_.valid()) {
  //   future_.wait();
  // }
  // future_ = executor_->run(taskflow_);
}

void Application::LoadScene() {
  if (bmp_) {
    bmp_->Clear();
  }

  if (camera_) {
    camera_->Cancel();
  }

  // if (future_.valid()) {
  //   future_.wait();
  //   future_ = {};
  // }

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
  // if (future_.valid()) {
  //   future_.wait();
  // }

  rlImGuiShutdown();
  raylib::CloseWindow();
}
