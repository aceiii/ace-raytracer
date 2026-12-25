#pragma once

#include "app/raytracing/hittable/hittable.hpp"
#include "app/raytracing/hittable/hittable_list.hpp"
#include "app/camera.hpp"
#include "app/bitmap.hpp"
#include "app/scene_info.hpp"

#include <atomic>
#include <stop_token>
#include <semaphore>
#include <thread>


struct RaytracerConfig {
  size_t screen_width;
  size_t screen_height;
  size_t num_threads;
};


class Raytracer {
public:
  int num_samples{20};
  int max_depth{5};

public:
  bool Initialize(RaytracerConfig config);
  void Cleanup();

  void LoadScene(SceneInfo& scene);

  void ClearBitmap();
  void StartRender();
  void StopRender();

  bool IsRendering() const;
  bool IsComplete() const;

  Bitmap& GetBitmap() const;
  HittableList& GetWorld() const;

protected:
  void Render(const Hittable& world, Bitmap& out_bmp, std::stop_token parent_stop);

private:
  RaytracerConfig config_;
  std::unique_ptr<Camera> camera_;
  std::unique_ptr<HittableList> world_;
  std::unique_ptr<Bitmap> bmp_;
  std::atomic<bool> stopped_ = true;
  std::atomic<bool> done_ = false;
  std::jthread render_thread_;
  std::unique_ptr<std::counting_semaphore<32>> worker_semaphore_;

};
