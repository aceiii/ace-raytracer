#include "app/ui/applog_sink.hpp"
#include "app/ui/interface.hpp"
#include "app/ui/themes.hpp"
#include "extern/rlimgui_compat.hpp"

#include <filesystem>
#include <imgui.h>
#include <imgui_internal.h>
#include <spdlog/spdlog.h>

namespace fs = std::filesystem;

using namespace std::string_literals;

namespace {
  constexpr std::string kImGuiIniFilename{"imgui.ini"};
  constexpr std::array kThemeItems{
    std::make_tuple("Default"s, themes::SetupImGuiDefaultStyle),
    std::make_tuple("Dark"s, themes::SetupImGuiDarkStyle),
    std::make_tuple("Sapphire"s, themes::SetupImGuiSapphireStyle),
    std::make_tuple("Dark Pastel"s, themes::SetupImGuiDarkPastelStyle)
  };

  bool init_dockspace{true};
  size_t theme_index{0};
}

static void LoadTheme() {
  std::get<1>(kThemeItems[theme_index])();
}

bool Interface::Initialize() {
  auto logger = spdlog::default_logger();
  auto sink = std::make_shared<AppLogSink>(app_log_);
  logger->sinks().push_back(sink);

  spdlog::info("Initializing Interface...");

  rlImGuiSetup(true);

  LoadTheme();

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

  const fs::path ini_file{kImGuiIniFilename};
  if (fs::exists(ini_file)) {
    spdlog::info("Loading ImGui Init Settings file");
    ImGui::LoadIniSettingsFromDisk(ini_file.c_str());
    init_dockspace = false;
  }

  return true;
}

void Interface::Render() {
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
      // if (camera_->IsRendering() && !camera_->IsComplete()) {
      //     status_text = "IsRendering...";
      //     button_text = "Cancel IsRendering";
      // } else if (camera_->IsComplete()) {
      //     status_text = "Done";
      // }

      ImGui::Text("%s", status_text.data());

      std::string right_text = fmt::format("FPS: {}", raylib::GetFPS());
      float text_width = ImGui::CalcTextSize(right_text.c_str()).x;
      ImGui::SetCursorPosX(ImGui::GetWindowWidth() - text_width - ImGui::GetStyle().ItemSpacing.x);
      ImGui::Text("%s", right_text.c_str());

      ImGui::EndMenuBar();
    }
    ImGui::End();
  }

  if (init_dockspace) {
    ResetLayout();
  } else {
    ImGui::DockSpaceOverViewport(0, viewport, ImGuiDockNodeFlags_PassthruCentralNode);
  }

  ImGuiKeyChord quit_chord = ImGuiMod_Ctrl | ImGuiKey_Q;

  if (ImGui::Shortcut(quit_chord, ImGuiInputFlags_RouteGlobal)) {
    Quit();
  }

  if (ImGui::BeginMainMenuBar()) {
    if (ImGui::BeginMenu("File")) {
      if (ImGui::MenuItem("Quit", ImGui::GetKeyChordName(quit_chord))) {
        Quit();
      }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View")) {
      if (ImGui::BeginMenu("Theme")) {
        for (int i = 0; i < kThemeItems.size(); ++i) {
          const auto& item = kThemeItems[i];
          const auto& name = std::get<0>(item);
          if (ImGui::MenuItem(name.c_str(), nullptr, theme_index == i)) {
            theme_index = i;
            LoadTheme();
          }
        }
        ImGui::EndMenu();
      }
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Window")) {
      ImGui::MenuItem("Demo", nullptr, &show_demo_window);
      ImGui::Separator();
      ImGui::MenuItem("Console Logs", nullptr, &show_console_logs);
      ImGui::MenuItem("Render Options", nullptr, &show_render_options);
      ImGui::MenuItem("Scene Graph", nullptr, &show_scene_graph);
      ImGui::Separator();
      if (ImGui::MenuItem("Reset Layout")) {
        init_dockspace = true;
      }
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
    if (ImGui::Begin("Console Logs", &show_console_logs, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar)) {
      app_log_.Draw();
    }
    ImGui::End();
  }

  if (show_render_options) {
    if (ImGui::Begin("Render Options", &show_render_options)) {
      // ImGui::DragInt("Samples", &samples, 1.0f, 1, 1000, "%d", ImGuiSliderFlags_AlwaysClamp);
      // ImGui::DragInt("Max Depth", &max_depth, 1.0f, 1, 100, "%d", ImGuiSliderFlags_AlwaysClamp);
      // ImGui::NewLine();

      // if (camera_->IsRendering() && !camera_->IsComplete()) {
      //   if (ImGui::Button("Cancel Render", ImVec2(-FLT_MIN, 0.0f))) {
      //     // StopRenderThreads();
      //   }
      // } else {
      //   if (ImGui::Button("Render", ImVec2(-FLT_MIN, 0.0f))) {
      //     // RestartRenderThreads();
      //   }
      // }

      if (ImGui::Button("Log Trace")) {
        spdlog::trace("Hello, world!");
      }
      if (ImGui::Button("Log Info")) {
        spdlog::info("Hello, world!");
      }
      if (ImGui::Button("Log Debug")) {
        spdlog::debug("Hello, world!");
      }
      if (ImGui::Button("Log Warn")) {
        spdlog::warn("Hello, world!");
      }
      if (ImGui::Button("Log Error")) {
        spdlog::error("Hello, world!");
      }
      if (ImGui::Button("Log Critical")) {
        spdlog::critical("Hello, world!");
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

void Interface::Cleanup() {
  spdlog::info("Cleaning up Interface...");
  rlImGuiShutdown();
}

void Interface::Quit() {
  if (on_quit) {
    on_quit();
  }
}

void Interface::ResetLayout() {
  init_dockspace = false;

  ImGuiViewport* viewport = ImGui::GetMainViewport();
  ImGuiID dockspace_id = ImGui::DockSpaceOverViewport(0, viewport, ImGuiDockNodeFlags_PassthruCentralNode);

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
