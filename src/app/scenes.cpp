#include "app/raytracing/hittable/box.hpp"
#include "app/raytracing/hittable/bvh_node.hpp"
#include "app/raytracing/hittable/constant_medium.hpp"
#include "app/raytracing/hittable/hittable_list.hpp"
#include "app/raytracing/hittable/quad.hpp"
#include "app/raytracing/hittable/rotate_y.hpp"
#include "app/raytracing/hittable/sphere.hpp"
#include "app/raytracing/hittable/translate.hpp"
#include "app/raytracing/material/dielectric.hpp"
#include "app/raytracing/material/diffuse_light.hpp"
#include "app/raytracing/material/lambertian.hpp"
#include "app/raytracing/material/material.hpp"
#include "app/raytracing/material/metal.hpp"
#include "app/raytracing/texture/checker_texture.hpp"
#include "app/raytracing/texture/image_texture.hpp"
#include "app/raytracing/texture/noise_texture.hpp"
#include "app/scenes.hpp"
#include "core/colour.hpp"
#include "core/point3.hpp"
#include "core/vec3.hpp"

#include <memory>


using namespace std::string_literals;

SceneInfo RandomSpheres() {
  HittableList world;

  auto checker = std::make_shared<CheckerTexture>(0.32, Colour{0.2, 0.3, 0.1, 1.0}, Colour{0.9, 0.9, 0.9, 1.0});
  auto ground_material = std::make_shared<Lambertian>(checker);
  world.Add(std::make_shared<Sphere>(Point3(0, -1000, 0), 1000, ground_material));

  for (int a = -11; a < 11; a++) {
    for (int b = -11; b < 11; b++) {
      auto choose_mat = Random::Shared().NextDouble();
      auto center = Point3(a + 0.9 * Random::Shared().NextDouble(), 0.2, b + 0.9 * Random::Shared().NextDouble());

      if ((center - Point3(4, 0.2, 0)).Length() > 0.9) {
        std::shared_ptr<Material> sphere_material;

        if (choose_mat < 0.8) {
          // diffuse
          auto albedo = Colour::FromVec3(Vec3::Random() * Vec3::Random());
          sphere_material = std::make_shared<Lambertian>(albedo);
          auto center2 = center + Vec3(0, Random::Shared().NextDouble(0, 0.5), 0);
          world.Add(std::make_shared<Sphere>(center, center2, 0.2, sphere_material));
        } else if (choose_mat < 0.95) {
          // metal
          auto albedo = Colour::FromVec3(Vec3::Random(0.5, 1));
          auto fuzz = Random::Shared().NextDouble(0, 0.5);
          sphere_material = std::make_shared<Metal>(albedo, fuzz);
          world.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
        } else {
          // glass
          sphere_material = std::make_shared<Dieletric>(1.5);
          world.Add(std::make_shared<Sphere>(center, 0.2, sphere_material));
        }
      }
    }
  }

  auto material1 = std::make_shared<Dieletric>(1.5);
  world.Add(std::make_shared<Sphere>(Point3(0, 1, 0), 1.0, material1));

  auto material2 = std::make_shared<Lambertian>(Colour(0.4, 0.2, 0.1, 1.0));
  world.Add(std::make_shared<Sphere>(Point3(-4, 1, 0), 1.0, material2));

  auto material3 = std::make_shared<Metal>(Colour(0.7, 0.6, 0.5, 1.0), 0.0);
  world.Add(std::make_shared<Sphere>(Point3(4, 1, 0), 1.0, material3));

  SceneInfo scene;
  scene.world = world;
  scene.vfov = 20;
  scene.lookfrom = Point3(13, 2, 3);
  scene.lookat = Point3(0, 0, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0.6;
  scene.focus_dist = 10.0;
  scene.background = Colour(0.7, 0.8, 1.0, 1.0);

  return scene;
}

SceneInfo TwoSpheres() {
  HittableList world;

  auto checker = std::make_shared<CheckerTexture>(0.8, Colour{0.2, 0.3, 0.1, 1.0}, Colour{0.9, 0.9, 0.9, 1.0});
  auto checker_material = std::make_shared<Lambertian>(checker);

  world.Add(std::make_shared<Sphere>(Point3(0, -10, 0), 10, checker_material));
  world.Add(std::make_shared<Sphere>(Point3(0, 10, 0), 10, checker_material));

  SceneInfo scene;
  scene.world = world;
  scene.vfov = 20;
  scene.lookfrom = Point3(13, 2, 3);
  scene.lookat = Point3(0, 0, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.focus_dist = 10.0;
  scene.background = Colour(0.7, 0.8, 1.0, 1.0);

  return scene;
}

SceneInfo Earth() {
  HittableList world;

  auto earth_texture = std::make_shared<ImageTexture>("earthmap.jpg");
  auto earth_surface = std::make_shared<Lambertian>(earth_texture);
  auto globe = std::make_shared<Sphere>(Point3(0, 0, 0), 2, earth_surface);

  world.Add(globe);

  SceneInfo scene;
  scene.world = world;
  scene.vfov = 20;
  scene.lookfrom = Point3(0, 0, 12);
  scene.lookat = Point3(0, 0, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.focus_dist = 10.0;
  scene.background = Colour(0.7, 0.8, 1.0, 1.0);

  return scene;
}

SceneInfo TwoPerlinSpheres() {
  SceneInfo scene;

  auto pertext = std::make_shared<NoiseTexture>(4);
  scene.world.Add(std::make_shared<Sphere>(Point3(0, -1000, 0), 1000, std::make_shared<Lambertian>(pertext)));
  scene.world.Add(std::make_shared<Sphere>(Point3(0, 2, 0), 2, std::make_shared<Lambertian>(pertext)));

  scene.vfov = 20;
  scene.lookfrom = Point3(13, 2, 3);
  scene.lookat = Point3(0, 0, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.focus_dist = 10.0;
  scene.background = Colour(0.7, 0.8, 1.0, 1.0);

  return scene;
}

SceneInfo Quads() {
  SceneInfo scene;

  auto left_red = std::make_shared<Lambertian>(Colour(1.0, 0.2, 0.2, 1.0));
  auto back_green = std::make_shared<Lambertian>(Colour(0.2, 1.0, 0.2, 1.0));
  auto right_blue = std::make_shared<Lambertian>(Colour(0.2, 0.2, 1.0, 1.0));
  auto upper_orange = std::make_shared<Lambertian>(Colour(1.0, 0.5, 0.0, 1.0));
  auto lower_teal = std::make_shared<Lambertian>(Colour(0.2, 0.8, 0.8, 1.0));

  scene.world.Add(std::make_shared<Quad>(Point3(-3, -2, 5), Vec3(0, 0, -4), Vec3(0, 4, 0), left_red));
  scene.world.Add(std::make_shared<Quad>(Point3(-2, -2, 0), Vec3(4, 0,  0), Vec3(0, 4, 0), back_green));
  scene.world.Add(std::make_shared<Quad>(Point3( 3, -2, 1), Vec3(0, 0,  4), Vec3(0, 4, 0), right_blue));
  scene.world.Add(std::make_shared<Quad>(Point3(-2,  3, 1), Vec3(4, 0,  0), Vec3(0, 0, 4), upper_orange));
  scene.world.Add(std::make_shared<Quad>(Point3(-2, -3, 5), Vec3(4, 0,  0), Vec3(0, 0,-4), lower_teal));

  scene.vfov = 80;
  scene.lookfrom = Point3(0, 0, 9);
  scene.lookat = Point3(0, 0, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.focus_dist = 10.0;
  scene.background = Colour(0.7, 0.8, 1.0, 1.0);

  return scene;
}

SceneInfo SimpleLight() {
  SceneInfo scene;

  auto pertext = std::make_shared<NoiseTexture>(4);
  scene.world.Add(std::make_shared<Sphere>(Point3(0, -1000, 0), 1000, std::make_shared<Lambertian>(pertext)));
  scene.world.Add(std::make_shared<Sphere>(Point3(0, 2, 0), 2, std::make_shared<Lambertian>(pertext)));

  auto difflight = std::make_shared<DiffuseLight>(Colour(4, 4, 4, 1.0));
  scene.world.Add(std::make_shared<Sphere>(Point3(0, 7, 0), 2, difflight));
  scene.world.Add(std::make_shared<Quad>(Point3(3, 1, -2), Vec3(2, 0, 0), Vec3(0, 2, 0), difflight));

  scene.vfov = 20;
  scene.lookfrom = Point3(26, 3, 6);
  scene.lookat = Point3(0, 2, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.background = Colour(0, 0, 0, 1.0);

  return scene;
}

SceneInfo CornellBox() {
  SceneInfo scene;

  auto red = std::make_shared<Lambertian>(Colour(0.65, 0.05, 0.05, 1.0));
  auto white = std::make_shared<Lambertian>(Colour(0.73, 0.73, 0.73, 1.0));
  auto green = std::make_shared<Lambertian>(Colour(0.12, 0.45, 0.15, 1.0));
  auto light = std::make_shared<DiffuseLight>(Colour(15, 15, 15, 1.0));

  scene.world.Add(std::make_shared<Quad>(Point3(555, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), green));
  scene.world.Add(std::make_shared<Quad>(Point3(0, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), red));
  scene.world.Add(std::make_shared<Quad>(Point3(343, 554, 332), Vec3(-130, 0, 0), Vec3(0, 0, -105), light));
  scene.world.Add(std::make_shared<Quad>(Point3(0, 0, 0), Vec3(555, 0, 0), Vec3(0, 0, 555), white));
  scene.world.Add(std::make_shared<Quad>(Point3(555, 555, 555), Vec3(-555, 0, 0), Vec3(0, 0, -555), white));
  scene.world.Add(std::make_shared<Quad>(Point3(0, 0, 555), Vec3(555, 0, 0), Vec3(0, 555, 0), white));

  std::shared_ptr<Hittable> box1 = Box(Point3(0, 0, 0), Point3(165, 330, 165), white);
  box1 = std::make_shared<RotateY>(box1, Angle{15.0});
  box1 = std::make_shared<Translate>(box1, Vec3(265, 0, 295));
  scene.world.Add(box1);

  std::shared_ptr<Hittable> box2 = Box(Point3(0, 0, 0), Point3(165, 165, 165), white);
  box2 = std::make_shared<RotateY>(box2, Angle{-18.0});
  box2 = std::make_shared<Translate>(box2, Vec3(130, 0, 65));
  scene.world.Add(box2);

  scene.vfov = 40;
  scene.lookfrom = Point3(278, 278, -800);
  scene.lookat = Point3(278, 278, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.background = Colour(0, 0, 0, 1.0);

  return scene;
}

SceneInfo CornellSmoke() {
  SceneInfo scene;

  auto red = std::make_shared<Lambertian>(Colour(0.65, 0.05, 0.05, 1.0));
  auto white = std::make_shared<Lambertian>(Colour(0.73, 0.73, 0.73, 1.0));
  auto green = std::make_shared<Lambertian>(Colour(0.12, 0.45, 0.15, 1.0));
  auto light = std::make_shared<DiffuseLight>(Colour(15, 15, 15, 1.0));

  scene.world.Add(std::make_shared<Quad>(Point3(555, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), green));
  scene.world.Add(std::make_shared<Quad>(Point3(0, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), red));
  scene.world.Add(std::make_shared<Quad>(Point3(113, 554, 127), Vec3(330, 0, 0), Vec3(0, 0, 305), light));
  scene.world.Add(std::make_shared<Quad>(Point3(0, 0, 0), Vec3(555, 0, 0), Vec3(0, 0, 555), white));
  scene.world.Add(std::make_shared<Quad>(Point3(555, 555, 555), Vec3(-555, 0, 0), Vec3(0, 0, -555), white));
  scene.world.Add(std::make_shared<Quad>(Point3(0, 0, 555), Vec3(555, 0, 0), Vec3(0, 555, 0), white));

  std::shared_ptr<Hittable> box1 = Box(Point3(0, 0, 0), Point3(165, 330, 165), white);
  box1 = std::make_shared<RotateY>(box1, Angle{15.0});
  box1 = std::make_shared<Translate>(box1, Vec3(265, 0, 295));

  std::shared_ptr<Hittable> box2 = Box(Point3(0, 0, 0), Point3(165, 165, 165), white);
  box2 = std::make_shared<RotateY>(box2, Angle{-18.0});
  box2 = std::make_shared<Translate>(box2, Vec3(130, 0, 65));

  scene.world.Add(std::make_shared<ConstantMedium>(box1, 0.01, Colour{0, 0, 0, 1.0}));
  scene.world.Add(std::make_shared<ConstantMedium>(box2, 0.01, Colour{1, 1, 1, 1.0}));

  scene.vfov = 40;
  scene.lookfrom = Point3(278, 278, -800);
  scene.lookat = Point3(278, 278, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.background = Colour(0, 0, 0, 1.0);
  return scene;
}

SceneInfo FinalScene() {
  SceneInfo scene;

  HittableList boxes1;
  auto ground = std::make_shared<Lambertian>(Colour(0.48, 0.83, 0.53, 1.0));

  int boxes_per_side = 20;
  for (int i = 0; i < boxes_per_side; i += 1) {
    for (int j = 0; j < boxes_per_side; j += 1) {
      auto w = 100.0;
      auto x0 = -1000.0 + i * w;
      auto z0 = -1000.0 + j * w;
      auto y0 = 0.0;
      auto x1 = x0 + w;
      auto y1 = Random::Shared().NextDouble(1, 101);
      auto z1 = z0 + w;

      boxes1.Add(Box(Point3(x0, y0, z0), Point3(x1, y1, z1), ground));
    }
  }

  scene.world.Add(std::make_shared<BvhNode>(boxes1));

  auto light = std::make_shared<DiffuseLight>(Colour(7, 7, 7, 1.0));
  scene.world.Add(std::make_shared<Quad>(Point3(123, 554, 147), Vec3(300, 0, 0), Vec3(0, 0, 265), light));

  auto center1 = Point3(400, 400, 200);
  auto center2 = center1 + Vec3(30, 0, 0);
  auto sphere_material = std::make_shared<Lambertian>(Colour(0.7, 0.3, 0.1, 1.0));
  scene.world.Add(std::make_shared<Sphere>(center1, center2, 50, sphere_material));

  scene.world.Add(std::make_shared<Sphere>(Point3(260, 150, 45), 50, std::make_shared<Dieletric>(1.5)));
  scene.world.Add(std::make_shared<Sphere>(Point3(0, 150, 145), 50, std::make_shared<Metal>(Colour(0.8, 0.8, 0.9, 1.0), 1.0)));

  auto boundary = std::make_shared<Sphere>(Point3(360, 150, 145), 70, std::make_shared<Dieletric>(1.5));
  scene.world.Add(boundary);
  scene.world.Add(std::make_shared<ConstantMedium>(boundary, 0.2, Colour{0.2, 0.4, 0.9, 1.0}));

  boundary = std::make_shared<Sphere>(Point3(0, 0, 0), 5000, std::make_shared<Dieletric>(1.5));
  scene.world.Add(std::make_shared<ConstantMedium>(boundary, 0.0001, Colour{1.0, 1.0, 1.0, 1.0}));

  auto emat = std::make_shared<Lambertian>(std::make_shared<ImageTexture>("earthmap.jpg"));
  scene.world.Add(std::make_shared<Sphere>(Point3(400, 200, 400), 100, emat));

  auto pertext = std::make_shared<NoiseTexture>(0.1);
  scene.world.Add(std::make_shared<Sphere>(Point3(220, 280, 300), 80, std::make_shared<Lambertian>(pertext)));

  HittableList boxes2;
  auto white = std::make_shared<Lambertian>(Colour(0.73, 0.73, 0.73, 1.0));
  int ns = 1000;
  for (int j = 0; j < ns; j += 1) {
    boxes2.Add(std::make_shared<Sphere>(Point3::FromVec3(Vec3::Random(0, 165)), 10, white));
  }

  scene.world.Add(std::make_shared<Translate>(std::make_shared<RotateY>(std::make_shared<BvhNode>(boxes2), Angle{15.0}), Vec3(-100, 270, 395)));

  scene.vfov = 40;
  scene.lookfrom = Point3(478, 278, -600);
  scene.lookat = Point3(278, 278, 0);
  scene.vup = Vec3(0, 1, 0);
  scene.defocus_angle = 0;
  scene.background = Colour(0, 0, 0, 1.0);
  return scene;
}

namespace {
  using namespace scenes;

  std::vector<scenes::AvailableScene> global_scenes = {
    AvailableScene{"Random spheres"s, RandomSpheres},
    AvailableScene{"Two spheres"s, TwoSpheres},
    AvailableScene{"Earth"s, Earth},
    AvailableScene{"Two perlin spheres"s, TwoPerlinSpheres},
    AvailableScene{"Quads"s, Quads},
    AvailableScene{"Simple light"s, SimpleLight},
    AvailableScene{"Cornell box"s, CornellBox},
    AvailableScene{"Final scene"s, FinalScene}
  };
}

const std::vector<scenes::AvailableScene>& scenes::GetAvailableScenes() {
  return global_scenes;
}

std::optional<scenes::AvailableScene> scenes::GetSceneByIndex(int idx) {
  if (idx < 0 || idx >= global_scenes.size()) {
    return std::nullopt;
  }

  return global_scenes[idx];
}
