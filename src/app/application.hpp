#pragma once

#include "app/args.hpp"
#include "app/bitmap.hpp"
#include "app/camera.hpp"
#include "app/raytracing/hittable/hittable_list.hpp"
#include "app/ui/interface.hpp"
#include "gfx/raylib_window.hpp"

#include <memory>
#include <thread>


class Application {
public:
  int Run(args::Config config);

private:
  bool Initialize();
  void Update(float dt);
  void Render();
  void StopRenderThreads();
  void RestartRenderThreads();
  void LoadScene();
  void Cleanup();

private:
  bool quit_{false};
  args::Config config_;
  std::unique_ptr<Camera> camera_;
  std::unique_ptr<Bitmap> bmp_;
  std::unique_ptr<HittableList> world_;
  std::unique_ptr<Interface> interface_;
  std::unique_ptr<gfx::RaylibWindow> window_;

  std::jthread render_thread_;
};

