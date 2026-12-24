#include "app/ui/themes.hpp"

#include <imgui.h>


void themes::SetupImGuiDefaultStyle() {
  ImGui::GetStyle() = ImGuiStyle();
}

void themes::SetupImGuiDarkStyle() {
  ImGui::StyleColorsDark();

  ImGuiStyle& style = ImGui::GetStyle();
  style = ImGuiStyle();

  // --- 1. Sizing and Spacing (Modern & Tight) ---
  style.WindowPadding = ImVec2(8.0f, 8.0f);
  style.FramePadding = ImVec2(5.0f, 3.0f);
  style.CellPadding = ImVec2(6.0f, 4.0f);
  style.ItemSpacing = ImVec2(6.0f, 4.0f);
  style.ItemInnerSpacing = ImVec2(6.0f, 4.0f);
  style.ScrollbarSize = 13.0f;
  style.GrabMinSize = 10.0f;

  // --- 2. Borders & Rounding ---
  style.WindowBorderSize = 1.0f;
  style.ChildBorderSize = 1.0f;
  style.PopupBorderSize = 1.0f;
  style.FrameBorderSize = 1.0f;

  style.WindowRounding = 4.0f;
  style.ChildRounding = 3.0f;
  style.FrameRounding = 3.0f;
  style.PopupRounding = 3.0f;
  style.ScrollbarRounding = 9.0f;
  style.GrabRounding = 3.0f;
  style.TabRounding = 3.0f;
}

void themes::SetupImGuiSapphireStyle() {
  ImGuiStyle& style = ImGui::GetStyle();
  style = ImGuiStyle();

  ImVec4* colors = style.Colors;

  // --- 1. Sizing and Spacing ---
  style.WindowPadding = ImVec2(10.0f, 10.0f);
  style.FramePadding = ImVec2(6.0f, 4.0f);
  style.ItemSpacing = ImVec2(8.0f, 4.0f);
  style.ScrollbarSize = 15.0f;
  style.GrabMinSize = 10.0f;

  // --- 2. Borders & Rounding ---
  style.WindowRounding = 5.0f;
  style.FrameRounding = 4.0f;
  style.PopupRounding = 4.0f;
  style.ScrollbarRounding = 12.0f;
  style.GrabRounding = 3.0f;
  style.TabRounding = 4.0f;

  style.WindowBorderSize = 1.0f;
  style.FrameBorderSize = 1.0f;

  // --- 3. Color Palette ---

  // Text
  colors[ImGuiCol_Text] = ImVec4(0.90f, 0.93f, 0.97f, 1.00f);
  colors[ImGuiCol_TextDisabled] = ImVec4(0.40f, 0.50f, 0.65f, 1.00f);

  // Backgrounds
  colors[ImGuiCol_WindowBg] = ImVec4(0.07f, 0.09f, 0.12f, 1.00f); // Deep midnight
  colors[ImGuiCol_ChildBg] = ImVec4(0.09f, 0.12f, 0.16f, 1.00f);
  colors[ImGuiCol_PopupBg] = ImVec4(0.07f, 0.09f, 0.12f, 0.95f);

  // Borders
  colors[ImGuiCol_Border] = ImVec4(0.15f, 0.25f, 0.35f, 0.70f);
  colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

  // Frames (Inputs, Checkboxes, etc.)
  colors[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.18f, 0.26f, 1.00f);
  colors[ImGuiCol_FrameBgHovered] = ImVec4(0.18f, 0.28f, 0.40f, 1.00f);
  colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.38f, 0.55f, 1.00f);

  // Title Bars
  colors[ImGuiCol_TitleBg] = ImVec4(0.09f, 0.12f, 0.18f, 1.00f);
  colors[ImGuiCol_TitleBgActive] = ImVec4(0.14f, 0.22f, 0.35f, 1.00f);
  colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.05f, 0.08f, 0.12f, 1.00f);

  // Menus
  colors[ImGuiCol_MenuBarBg] = ImVec4(0.12f, 0.16f, 0.22f, 1.00f);

  // Scrollbars
  colors[ImGuiCol_ScrollbarBg] = ImVec4(0.06f, 0.08f, 0.11f, 1.00f);
  colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.20f, 0.32f, 0.48f, 1.00f);
  colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.28f, 0.42f, 0.60f, 1.00f);
  colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.35f, 0.50f, 0.75f, 1.00f);

  // Interactables
  colors[ImGuiCol_CheckMark] = ImVec4(0.40f, 0.70f, 1.00f, 1.00f);
  colors[ImGuiCol_SliderGrab] = ImVec4(0.30f, 0.55f, 0.85f, 1.00f);
  colors[ImGuiCol_SliderGrabActive] = ImVec4(0.45f, 0.75f, 1.00f, 1.00f);
  colors[ImGuiCol_Button] = ImVec4(0.18f, 0.35f, 0.55f, 1.00f);
  colors[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.48f, 0.75f, 1.00f);
  colors[ImGuiCol_ButtonActive] = ImVec4(0.35f, 0.60f, 0.90f, 1.00f);
  colors[ImGuiCol_Header] = ImVec4(0.18f, 0.35f, 0.55f, 1.00f);
  colors[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.48f, 0.75f, 1.00f);
  colors[ImGuiCol_HeaderActive] = ImVec4(0.35f, 0.60f, 0.90f, 1.00f);

  // Tabs
  colors[ImGuiCol_Tab] = ImVec4(0.12f, 0.20f, 0.32f, 1.00f);
  colors[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.45f, 0.70f, 1.00f);
  colors[ImGuiCol_TabSelected] = ImVec4(0.18f, 0.35f, 0.55f, 1.00f);
  colors[ImGuiCol_TabDimmed] = ImVec4(0.08f, 0.12f, 0.18f, 1.00f);
  colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.12f, 0.20f, 0.32f, 1.00f);

  // Tables
  colors[ImGuiCol_TableHeaderBg] = ImVec4(0.15f, 0.25f, 0.40f, 1.00f);
  colors[ImGuiCol_TableBorderStrong] = ImVec4(0.20f, 0.35f, 0.55f, 1.00f);
  colors[ImGuiCol_TableBorderLight] = ImVec4(0.15f, 0.25f, 0.40f, 1.00f);
  colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.05f);

  // Misc
  colors[ImGuiCol_TextSelectedBg] = ImVec4(0.30f, 0.55f, 0.85f, 0.40f);
  colors[ImGuiCol_DragDropTarget] = ImVec4(0.50f, 0.80f, 1.00f, 0.90f);
  colors[ImGuiCol_NavHighlight] = ImVec4(0.40f, 0.70f, 1.00f, 1.00f);

#ifdef IMGUI_HAS_DOCK
  colors[ImGuiCol_DockingPreview] = ImVec4(0.25f, 0.50f, 0.80f, 0.50f);
  colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.07f, 0.09f, 0.12f, 1.00f);
#endif
}

void themes::SetupImGuiDarkPastelStyle() {
  ImGuiStyle& style = ImGui::GetStyle();
  style = ImGuiStyle();

  ImVec4* colors = style.Colors;

  // Backgrounds
  colors[ImGuiCol_WindowBg]           = ImVec4(0.12f, 0.13f, 0.15f, 1.00f); // Dark grey base
  colors[ImGuiCol_ChildBg]            = ImVec4(0.14f, 0.15f, 0.17f, 1.00f);
  colors[ImGuiCol_PopupBg]            = ImVec4(0.10f, 0.10f, 0.12f, 0.95f);
  colors[ImGuiCol_Border]             = ImVec4(0.30f, 0.33f, 0.42f, 0.40f);

  //Text
  colors[ImGuiCol_Text]               = ImVec4(0.90f, 0.93f, 0.95f, 1.00f);
  colors[ImGuiCol_TextDisabled]       = ImVec4(0.60f, 0.65f, 0.70f, 1.00f);

  // Headers
  colors[ImGuiCol_Header]             = ImVec4(0.36f, 0.42f, 0.55f, 0.60f);
  colors[ImGuiCol_HeaderHovered]      = ImVec4(0.44f, 0.50f, 0.68f, 0.80f);
  colors[ImGuiCol_HeaderActive]       = ImVec4(0.46f, 0.55f, 0.75f, 1.00f);

  // Buttons
  colors[ImGuiCol_Button]             = ImVec4(0.28f, 0.34f, 0.48f, 0.70f);
  colors[ImGuiCol_ButtonHovered]      = ImVec4(0.36f, 0.45f, 0.65f, 0.85f);
  colors[ImGuiCol_ButtonActive]       = ImVec4(0.40f, 0.50f, 0.70f, 1.00f);

  // Frames
  colors[ImGuiCol_FrameBg]            = ImVec4(0.20f, 0.22f, 0.28f, 1.00f);
  colors[ImGuiCol_FrameBgHovered]     = ImVec4(0.28f, 0.32f, 0.42f, 1.00f);
  colors[ImGuiCol_FrameBgActive]      = ImVec4(0.32f, 0.38f, 0.50f, 1.00f);

  // Tabs
  colors[ImGuiCol_Tab]                = ImVec4(0.26f, 0.30f, 0.42f, 0.80f);
  colors[ImGuiCol_TabHovered]         = ImVec4(0.36f, 0.42f, 0.58f, 1.00f);
  colors[ImGuiCol_TabSelected]          = ImVec4(0.42f, 0.50f, 0.68f, 1.00f);
  colors[ImGuiCol_TabDimmed]       = ImVec4(0.20f, 0.24f, 0.32f, 0.80f);
  colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.30f, 0.36f, 0.50f, 1.00f);

  // Titles
  colors[ImGuiCol_TitleBg]            = ImVec4(0.20f, 0.25f, 0.30f, 1.00f);
  colors[ImGuiCol_TitleBgActive]      = ImVec4(0.25f, 0.30f, 0.40f, 1.00f);
  colors[ImGuiCol_TitleBgCollapsed]   = ImVec4(0.10f, 0.12f, 0.15f, 0.75f);

  // Scrollbars
  colors[ImGuiCol_ScrollbarBg]        = ImVec4(0.13f, 0.14f, 0.18f, 1.00f);
  colors[ImGuiCol_ScrollbarGrab]      = ImVec4(0.25f, 0.30f, 0.38f, 0.60f);
  colors[ImGuiCol_ScrollbarGrabHovered]=ImVec4(0.35f, 0.40f, 0.50f, 0.80f);
  colors[ImGuiCol_ScrollbarGrabActive]= ImVec4(0.45f, 0.50f, 0.65f, 1.00f);

  // Checkboxes / Radios
  colors[ImGuiCol_CheckMark]          = ImVec4(0.80f, 0.85f, 1.00f, 1.00f);

  // Sliders
  colors[ImGuiCol_SliderGrab]         = ImVec4(0.50f, 0.65f, 0.90f, 1.00f);
  colors[ImGuiCol_SliderGrabActive]   = ImVec4(0.60f, 0.75f, 1.00f, 1.00f);

  // Resize Grip
  colors[ImGuiCol_ResizeGrip]         = ImVec4(0.30f, 0.40f, 0.50f, 0.60f);
  colors[ImGuiCol_ResizeGripHovered]  = ImVec4(0.40f, 0.50f, 0.60f, 0.80f);
  colors[ImGuiCol_ResizeGripActive]   = ImVec4(0.50f, 0.60f, 0.80f, 1.00f);

  // Separator
  colors[ImGuiCol_Separator]          = ImVec4(0.35f, 0.40f, 0.48f, 0.7f);
  colors[ImGuiCol_SeparatorHovered]   = ImVec4(0.50f, 0.60f, 0.72f, 0.9f);
  colors[ImGuiCol_SeparatorActive]    = ImVec4(0.65f, 0.70f, 0.85f, 1.0f);

  // Menus and Tooltips
  colors[ImGuiCol_MenuBarBg]          = ImVec4(0.14f, 0.15f, 0.17f, 1.00f);
  // colors[ImGuiCol_TooltipBg]          = ImVec4(0.18f, 0.20f, 0.25f, 0.95f);

  // Drag & Drop
  colors[ImGuiCol_DragDropTarget]     = ImVec4(0.50f, 0.85f, 1.00f, 0.90f);

  // Style Metrics
  style.WindowRounding    = 8.0f;
  style.ChildRounding     = 6.0f;
  style.FrameRounding     = 5.0f;
  style.PopupRounding     = 6.0f;
  style.ScrollbarRounding = 5.0f;
  style.GrabRounding      = 4.0f;
  style.TabRounding       = 5.0f;

  style.WindowBorderSize  = 0.0f;
  style.FrameBorderSize   = 0.0f;
  style.PopupBorderSize   = 1.0f;

  style.WindowPadding     = ImVec2(16, 16);
  style.FramePadding      = ImVec2(10, 6);
  style.ItemSpacing       = ImVec2(10, 10);
  style.ItemInnerSpacing  = ImVec2(6, 4);
  style.IndentSpacing     = 20.0f;
}
