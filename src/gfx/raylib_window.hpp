#pragma once

#include "core/angle.hpp"
#include "core/colour.hpp"
#include "core/dimensions.hpp"
#include "core/point2.hpp"
#include "core/rectangle.hpp"

#include <functional>
#include <memory>
#include <span>
#include <string_view>


namespace gfx {
  struct IRenderer;

  using ResourceHandle = size_t;

  using RenderCallback = std::function<void(IRenderer* ops)>;

  struct IRenderer {
    virtual ~IRenderer() = default;

    virtual Dimensions GetWindowDimensions() = 0;

    virtual ResourceHandle LoadTexture(std::string_view filename) = 0;
    virtual ResourceHandle CreateTexture(size_t width, size_t height) = 0;
    virtual ResourceHandle CreateRenderTexture(size_t width, size_t height) = 0;
    virtual void FreeResource(ResourceHandle handle) = 0;

    virtual void RenderToTexture(ResourceHandle texture_id, RenderCallback callback) = 0;
    virtual void Render(RenderCallback callback) = 0;

    virtual void UpdateTexture(ResourceHandle texture_id, std::span<Pixel> pixels) = 0;
    virtual void DrawTexture(ResourceHandle texture_id) = 0;
    virtual void DrawTextureAdvanced(ResourceHandle texture_id, Rectangle source, Rectangle dest, Point2 origin, Angle rotation, Colour tint) = 0;

    virtual void ClearBackground(Colour colour) = 0;
  };

  class RaylibWindow : public IRenderer {
  public:
    RaylibWindow();
    ~RaylibWindow();

    RaylibWindow(const RaylibWindow&) = delete;
    RaylibWindow(RaylibWindow&&) = delete;
    RaylibWindow& operator=(const RaylibWindow&) = delete;
    RaylibWindow& operator=(RaylibWindow&&) = delete;

    bool Initialize(size_t width, size_t height, std::string_view title);
    bool IsValid() const;
    void Cleanup();
    void SetLogLevel(const std::string& level);

    Dimensions GetWindowDimensions() override;

    ResourceHandle LoadTexture(std::string_view filename) override;
    ResourceHandle CreateTexture(size_t width, size_t height) override;
    ResourceHandle CreateRenderTexture(size_t width, size_t height) override;
    void FreeResource(ResourceHandle handle) override;

    void RenderToTexture(ResourceHandle texture_id, RenderCallback callback) override;
    void Render(RenderCallback callback) override;

    void UpdateTexture(ResourceHandle texture_id, std::span<Pixel> pixels) override;
    void DrawTexture(ResourceHandle texture_id) override;
    void DrawTextureAdvanced(ResourceHandle texture_id, Rectangle source, Rectangle dest, Point2 origin, Angle rotation, Colour tint) override;

    void ClearBackground(Colour colour) override;

  private:
    struct Context;
    std::unique_ptr<Context> context_;
  };

}
