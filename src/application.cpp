#include "application.hpp"
#include "scenes.hpp"

#include "bitmap.h"
#include "bvh.h"
#include "camera.h"
#include "constant_medium.h"
#include "hittable_list.h"
#include "material.h"
#include "quad.h"
#include "raylib_window.h"
#include "rtweekend.h"
#include "sphere.h"
#include "texture.h"


int Application::Run(args::Config config) {
  config_ = std::move(config);

  auto scene = scene::GetAvailableScenes()[0].build();
  auto world = hittable_list(std::make_shared<bvh_node>(scene.world));

  camera cam;
  cam.aspect_ratio = 16.0 / 9.0;
  cam.image_width = 1024;
  cam.samples_per_pixel = 20;
  cam.max_depth = 5;
  cam.vfov = scene.vfov;
  cam.lookfrom = scene.lookfrom;
  cam.lookat = scene.lookat;
  cam.vup = scene.vup;
  cam.defocus_angle = scene.defocus_angle;
  cam.focus_dist = scene.focus_dist;
  cam.background = scene.background;
  cam.init();

  auto dims = cam.get_image_dimensions();
  auto bmp = std::make_shared<bitmap>(dims.width, dims.height);

  raylib_window rw;
  rw.num_threads = config_.num_threads;
  rw.log_level = config_.log_level;
  rw.run(cam, world, bmp);

  return 0;
}

bool Application::Initialize() {
  return true;
}

void Application::Update(float dt) {
}

void Application::Render() {
}
