#pragma once

#include "args.hpp"
#include "bitmap.hpp"
#include "camera.hpp"
#include "hittable/hittable_list.hpp"

#include <memory>
#include <taskflow/taskflow.hpp>


class Application {
public:
  int Run(args::Config config);

private:
  bool Initialize();
  void Update(float dt);
  void Render();
  void RenderInterface();
  void RestartRenderThreads();
  void LoadScene();
  void Cleanup();

private:
  args::Config config_;
  tf::Taskflow taskflow_;
  std::unique_ptr<tf::Executor> executor_;
  tf::Future<void> future_;
  std::unique_ptr<Camera> camera_;
  std::unique_ptr<Bitmap> bmp_;
  std::unique_ptr<HittableList> world_;
};

