#include "core/pixel.hpp"
#include "extern/raylib_namespaced.hpp"
#include "gfx/raylib_window.hpp"

#include <cassert>
#include <optional>
#include <queue>
#include <string>
#include <variant>
#include <spdlog/spdlog.h>


using namespace gfx;

using RaylibResourceType = std::variant<
  std::monostate,
  raylib::Texture2D,
  raylib::RenderTexture2D
>;

struct RaylibResource {
  bool active;
  RaylibResourceType resource;
};

struct RaylibWindow::Context {
  std::vector<RaylibResource> resources;
  std::queue<ResourceHandle> free;

  Context() {
    resources.reserve(1024);
  }

  template <typename T>
  ResourceHandle Add(T& resource) {
    ResourceHandle handle;

    if (!free.empty()) {
      handle = free.front();
      free.pop();
      resources.at(handle) = RaylibResource{
        .active = true,
        .resource = resource,
      };
    } else {
      handle = resources.size();
      resources.push_back(RaylibResource{
        .active = true,
        .resource = resource,
      });
    }
    return handle;
  }

  RaylibResource& GetResource(ResourceHandle handle) {
    assert(handle < resources.size() && "Invalid resource handle");
    auto& res = resources.at(handle);
    assert(res.active && "Resource handle is inactive");
    return res;
  }

  template <typename T>
  T* Get(ResourceHandle handle) {
    auto& res = GetResource(handle);
    if (!res.active) {
      return nullptr;
    }
    return std::get_if<T>(&res.resource);
  }

  void Remove(ResourceHandle handle) {
    auto& res = GetResource(handle);
    FreeResource(res);
    free.push(handle);
  }

  void Clear() {
    for (auto& res : resources) {
      FreeResource(res);
    }
    resources.clear();
    free = {};
  }

  void FreeResource(RaylibResource& res) {
    std::visit([this](auto& resource) {
      Free(resource);
    }, res.resource);
    res.resource = std::monostate{};
  }

  void Free(std::monostate&) {
    // do nothing
  }

  void Free(raylib::Texture2D& texture) {
    raylib::UnloadTexture(texture);
  }

  void Free(raylib::RenderTexture2D& texture) {
    raylib::UnloadRenderTexture(texture);
  }
};

RaylibWindow::RaylibWindow() {
}

RaylibWindow::~RaylibWindow() {
}

bool RaylibWindow::Initialize(size_t width, size_t height, std::string_view title) {
  std::string str_title{title};

  raylib::SetConfigFlags(raylib::FLAG_WINDOW_RESIZABLE);
  raylib::SetWindowMinSize(480, 320);
  raylib::InitWindow(width, height, str_title.c_str());
  raylib::SetTargetFPS(60);
  raylib::SetExitKey(raylib::KEY_NULL);

  context_ = std::make_unique<Context>();

  return true;
}

bool RaylibWindow::IsValid() const {
  return context_ != nullptr;
}

void RaylibWindow::Cleanup() {
  if (context_) {
    context_->Clear();
    raylib::CloseWindow();
  }
}

void gfx::RaylibWindow::SetLogLevel(const std::string &level) {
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
    spdlog::warn("Invalid log: {}", level);
  }
}

Dimensions RaylibWindow::GetWindowDimensions() {
  int width = raylib::GetScreenWidth();
  int height = raylib::GetScreenHeight();
  return Dimensions{ static_cast<double>(width), static_cast<double>(height) };
}

ResourceHandle RaylibWindow::LoadTexture(std::string_view filename) {
  std::string path{filename};
  raylib::Texture2D texture = raylib::LoadTexture(path.c_str());
  return context_->Add(texture);
}

ResourceHandle RaylibWindow::CreateTexture(size_t width, size_t height) {
  raylib::Image imgBlank = raylib::GenImageColor(width, height, raylib::BLANK);
  raylib::Texture2D texture = raylib::LoadTextureFromImage(imgBlank);
  raylib::UnloadImage(imgBlank);
  return context_->Add(texture);
}

ResourceHandle RaylibWindow::CreateRenderTexture(size_t width, size_t height) {
  raylib::RenderTexture2D texture = raylib::LoadRenderTexture(width, height);
  return context_->Add(texture);
}

void RaylibWindow::FreeResource(ResourceHandle handle) {
  context_->Remove(handle);
}

void RaylibWindow::RenderToTexture(ResourceHandle texture_id, RenderCallback callback) {
  auto res = context_->Get<raylib::RenderTexture2D>(texture_id);
  assert(res != nullptr && "Invalid handle");

  raylib::BeginTextureMode(*res);
  callback(this);
  raylib::EndTextureMode();
}

void RaylibWindow::Render(RenderCallback callback) {
  raylib::BeginDrawing();
  callback(this);
  raylib::EndDrawing();
}

void RaylibWindow::UpdateTexture(ResourceHandle texture_id, std::span<Pixel> pixels) {
  auto res = context_->Get<raylib::Texture2D>(texture_id);
  assert(res != nullptr && "Invalid handle");
  raylib::UpdateTexture(*res, pixels.data());
}

void RaylibWindow::DrawTexture(ResourceHandle texture_id) {
  auto res = context_->GetResource(texture_id);

  raylib::Texture2D* texture = nullptr;
  bool flip_y = false;

  if (std::holds_alternative<raylib::Texture2D>(res.resource)) {
    texture = &std::get<raylib::Texture2D>(res.resource);
  } else if (std::holds_alternative<raylib::RenderTexture2D>(res.resource)) {
    raylib::RenderTexture2D& render_target = std::get<raylib::RenderTexture2D>(res.resource);
    texture = &render_target.texture;
    flip_y = true;
  } else {
    std::unreachable();
  }

  auto screen_width = static_cast<float>(raylib::GetScreenWidth());
  auto screen_height = static_cast<float>(raylib::GetScreenHeight());
  auto texture_width = static_cast<float>(texture->width);
  auto texture_height = static_cast<float>(texture->height);

  raylib::Rectangle source{ 0.0f, 0.0f, texture_width, flip_y ? -texture_height : texture_height };
  raylib::Rectangle destination{ screen_width / 2.0f, screen_height / 2.0f, texture_width, texture_height };
  raylib::Vector2 origin{ texture_width / 2.0f, texture_height / 2.0f };
  float rotation = 0.0f;

  raylib::DrawTexturePro(*texture, source, destination, origin, rotation, raylib::WHITE);
}

void RaylibWindow::DrawTextureAdvanced(ResourceHandle texture_id, Rectangle source, Rectangle dest, Point2 origin, Angle rotation, Colour tint) {
  auto res = context_->GetResource(texture_id);
  raylib::Texture2D* texture_ptr = nullptr;

  if (std::holds_alternative<raylib::Texture2D>(res.resource)) {
    texture_ptr = &std::get<raylib::Texture2D>(res.resource);
  } else if (std::holds_alternative<raylib::RenderTexture2D>(res.resource)) {
    raylib::RenderTexture2D& render_texture = std::get<raylib::RenderTexture2D>(res.resource);
    texture_ptr = &render_texture.texture;
  }

  raylib::Rectangle raylib_src{
    .x = static_cast<float>(source.x),
    .y = static_cast<float>(source.y),
    .width = static_cast<float>(source.width),
    .height = static_cast<float>(source.height),
  };

  raylib::Rectangle raylib_dst{
    .x = static_cast<float>(dest.x),
    .y = static_cast<float>(dest.y),
    .width = static_cast<float>(dest.width),
    .height = static_cast<float>(dest.height),
  };

  raylib::Vector2 raylib_origin{
    .x = static_cast<float>(origin.x),
    .y = static_cast<float>(origin.y),
  };

  const Pixel px = tint.ToPixel();
  raylib::Color raylib_tint{
    .r = px.r,
    .g = px.g,
    .b = px.b,
    .a = px.a,
  };

  raylib::SetTextureWrap(*texture_ptr, raylib::TEXTURE_WRAP_REPEAT);
  raylib::DrawTexturePro(*texture_ptr, raylib_src, raylib_dst, raylib_origin, rotation.degrees, raylib_tint);
}

void RaylibWindow::ClearBackground(Colour colour) {
  Pixel px = colour.ToPixel();
  raylib::ClearBackground(raylib::Color{ px.r, px.g, px.b, px.a });
}
