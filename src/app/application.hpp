#pragma once

#include "args.hpp"
#include "bitmap.hpp"
#include "camera.hpp"
#include "hittable/hittable_list.hpp"
#include "ui/applog.hpp"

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

