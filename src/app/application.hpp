#pragma once

#include "app/args.hpp"
#include "app/bitmap.hpp"
#include "app/camera.hpp"
#include "app/raytracing/hittable/hittable_list.hpp"
#include "app/ui/applog.hpp"

#include <memory>
#include <thread>


class Application {
public:
  int Run(args::Config config);

private:
  bool Initialize();
  void Update(float dt);
  void Render();
  void RenderInterface();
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

  AppLog app_log_ {};

  std::jthread render_thread_;
};

