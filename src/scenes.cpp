#include "scenes.hpp"
#include "bvh.h"
#include "quad.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"
#include "constant_medium.h"

#include <memory>

using namespace std::string_literals;


SceneInfo random_spheres() {
    hittable_list world;

    auto checker = std::make_shared<checker_texture>(0.32, colour(0.2, 0.3, 0.1), colour(0.9, 0.9, 0.9));
    auto ground_material = std::make_shared<lambertian>(checker);
    world.add(std::make_shared<sphere>(point3(0, -1000, 0), 1000, ground_material));

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto choose_mat = random_double();
            auto center = point3(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

            if ((center - point3(4, 0.2, 0)).length() > 0.9) {
                std::shared_ptr<material> sphere_material;

                if (choose_mat < 0.8) {
                    // diffuse
                    auto albedo = colour::random() * colour::random();
                    sphere_material = std::make_shared<lambertian>(albedo);
                    auto center2 = center + vec3(0, random_double(0, 0.5), 0);
                    world.add(std::make_shared<sphere>(center, center2, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // metal
                    auto albedo = colour::random(0.5, 1);
                    auto fuzz = random_double(0, 0.5);
                    sphere_material = std::make_shared<metal>(albedo, fuzz);
                    world.add(std::make_shared<sphere>(center, 0.2, sphere_material));
                } else {
                    // glass
                    sphere_material = std::make_shared<dieletric>(1.5);
                    world.add(std::make_shared<sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<dieletric>(1.5);
    world.add(std::make_shared<sphere>(point3(0, 1, 0), 1.0, material1));

    auto material2 = std::make_shared<lambertian>(colour(0.4, 0.2, 0.1));
    world.add(std::make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

    auto material3 = std::make_shared<metal>(colour(0.7, 0.6, 0.5), 0.0);
    world.add(std::make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

    SceneInfo scene;
    scene.world = world;
    scene.vfov = 20;
    scene.lookfrom = point3(13, 2, 3);
    scene.lookat = point3(0, 0, 0);
    scene.vup = vec3(0, 1, 0);
    scene.defocus_angle = 0.6;
    scene.focus_dist = 10.0;
    scene.background = colour(0.7, 0.8, 1.0);

    return scene;
}

SceneInfo two_spheres() {
    hittable_list world;

    auto checker = std::make_shared<checker_texture>(0.8, colour(0.2, 0.3, 0.1), colour(0.9, 0.9, 0.9));
    auto checker_material = std::make_shared<lambertian>(checker);

    world.add(std::make_shared<sphere>(point3(0, -10, 0), 10, checker_material));
    world.add(std::make_shared<sphere>(point3(0, 10, 0), 10, checker_material));

    SceneInfo scene;
    scene.world = world;
    scene.vfov = 20;
    scene.lookfrom = point3(13, 2, 3);
    scene.lookat = point3(0, 0, 0);
    scene.vup = vec3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.focus_dist = 10.0;
    scene.background = colour(0.7, 0.8, 1.0);

    return scene;
}

SceneInfo earth() {
    hittable_list world;

    auto earth_texture = std::make_shared<image_texture>("earthmap.jpg");
    auto earth_surface = std::make_shared<lambertian>(earth_texture);
    auto globe = std::make_shared<sphere>(point3(0, 0, 0), 2, earth_surface);

    world.add(globe);

    SceneInfo scene;
    scene.world = world;
    scene.vfov = 20;
    scene.lookfrom = point3(0, 0, 12);
    scene.lookat = point3(0, 0, 0);
    scene.vup = vec3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.focus_dist = 10.0;
    scene.background = colour(0.7, 0.8, 1.0);

    return scene;
}

SceneInfo two_perlin_spheres() {
    SceneInfo scene;

    auto pertext = std::make_shared<noise_texture>(4);
    scene.world.add(std::make_shared<sphere>(point3(0, -1000, 0), 1000, std::make_shared<lambertian>(pertext)));
    scene.world.add(std::make_shared<sphere>(point3(0, 2, 0), 2, std::make_shared<lambertian>(pertext)));

    scene.vfov = 20;
    scene.lookfrom = point3(13, 2, 3);
    scene.lookat = point3(0, 0, 0);
    scene.vup = vec3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.focus_dist = 10.0;
    scene.background = colour(0.7, 0.8, 1.0);

    return scene;
}

SceneInfo quads() {
    SceneInfo scene;

    auto left_red = std::make_shared<lambertian>(colour(1.0, 0.2, 0.2));
    auto back_green = std::make_shared<lambertian>(colour(0.2, 1.0, 0.2));
    auto right_blue = std::make_shared<lambertian>(colour(0.2, 0.2, 1.0));
    auto upper_orange = std::make_shared<lambertian>(colour(1.0, 0.5, 0.0));
    auto lower_teal = std::make_shared<lambertian>(colour(0.2, 0.8, 0.8));

    scene.world.add(std::make_shared<quad>(point3(-3, -2, 5), vec3(0, 0, -4), vec3(0, 4, 0), left_red));
    scene.world.add(std::make_shared<quad>(point3(-2, -2, 0), vec3(4, 0,  0), vec3(0, 4, 0), back_green));
    scene.world.add(std::make_shared<quad>(point3( 3, -2, 1), vec3(0, 0,  4), vec3(0, 4, 0), right_blue));
    scene.world.add(std::make_shared<quad>(point3(-2,  3, 1), vec3(4, 0,  0), vec3(0, 0, 4), upper_orange));
    scene.world.add(std::make_shared<quad>(point3(-2, -3, 5), vec3(4, 0,  0), vec3(0, 0,-4), lower_teal));

    scene.vfov = 80;
    scene.lookfrom = point3(0, 0, 9);
    scene.lookat = point3(0, 0, 0);
    scene.vup = vec3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.focus_dist = 10.0;
    scene.background = colour(0.7, 0.8, 1.0);

    return scene;
}

SceneInfo simple_light() {
    SceneInfo scene;

    auto pertext = std::make_shared<noise_texture>(4);
    scene.world.add(std::make_shared<sphere>(point3(0, -1000, 0), 1000, std::make_shared<lambertian>(pertext)));
    scene.world.add(std::make_shared<sphere>(point3(0, 2, 0), 2, std::make_shared<lambertian>(pertext)));

    auto difflight = std::make_shared<diffuse_light>(colour(4, 4, 4));
    scene.world.add(std::make_shared<sphere>(point3(0, 7, 0), 2, difflight));
    scene.world.add(std::make_shared<quad>(point3(3, 1, -2), vec3(2, 0, 0), vec3(0, 2, 0), difflight));

    scene.vfov = 20;
    scene.lookfrom = point3(26, 3, 6);
    scene.lookat = point3(0, 2, 0);
    scene.vup = vec3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.background = colour(0, 0, 0);

    return scene;
}

SceneInfo cornell_box() {
    SceneInfo scene;

    auto red = std::make_shared<lambertian>(colour(0.65, 0.05, 0.05));
    auto white = std::make_shared<lambertian>(colour(0.73, 0.73, 0.73));
    auto green = std::make_shared<lambertian>(colour(0.12, 0.45, 0.15));
    auto light = std::make_shared<diffuse_light>(colour(15, 15, 15));

    scene.world.add(std::make_shared<quad>(point3(555, 0, 0), vec3(0, 555, 0), vec3(0, 0, 555), green));
    scene.world.add(std::make_shared<quad>(point3(0, 0, 0), vec3(0, 555, 0), vec3(0, 0, 555), red));
    scene.world.add(std::make_shared<quad>(point3(343, 554, 332), vec3(-130, 0, 0), vec3(0, 0, -105), light));
    scene.world.add(std::make_shared<quad>(point3(0, 0, 0), vec3(555, 0, 0), vec3(0, 0, 555), white));
    scene.world.add(std::make_shared<quad>(point3(555, 555, 555), vec3(-555, 0, 0), vec3(0, 0, -555), white));
    scene.world.add(std::make_shared<quad>(point3(0, 0, 555), vec3(555, 0, 0), vec3(0, 555, 0), white));

    std::shared_ptr<hittable> box1 = box(point3(0, 0, 0), point3(165, 330, 165), white);
    box1 = std::make_shared<rotate_y>(box1, Angle{15.0});
    box1 = std::make_shared<translate>(box1, vec3(265, 0, 295));
    scene.world.add(box1);

    std::shared_ptr<hittable> box2 = box(point3(0, 0, 0), point3(165, 165, 165), white);
    box2 = std::make_shared<rotate_y>(box2, Angle{-18.0});
    box2 = std::make_shared<translate>(box2, vec3(130, 0, 65));
    scene.world.add(box2);

    scene.vfov = 40;
    scene.lookfrom = point3(278, 278, -800);
    scene.lookat = point3(278, 278, 0);
    scene.vup = point3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.background = colour(0, 0, 0);

    return scene;
}

SceneInfo cornell_smoke() {
    SceneInfo scene;

    auto red = std::make_shared<lambertian>(colour(0.65, 0.05, 0.05));
    auto white = std::make_shared<lambertian>(colour(0.73, 0.73, 0.73));
    auto green = std::make_shared<lambertian>(colour(0.12, 0.45, 0.15));
    auto light = std::make_shared<diffuse_light>(colour(15, 15, 15));

    scene.world.add(std::make_shared<quad>(point3(555, 0, 0), vec3(0, 555, 0), vec3(0, 0, 555), green));
    scene.world.add(std::make_shared<quad>(point3(0, 0, 0), vec3(0, 555, 0), vec3(0, 0, 555), red));
    scene.world.add(std::make_shared<quad>(point3(113, 554, 127), vec3(330, 0, 0), vec3(0, 0, 305), light));
    scene.world.add(std::make_shared<quad>(point3(0, 0, 0), vec3(555, 0, 0), vec3(0, 0, 555), white));
    scene.world.add(std::make_shared<quad>(point3(555, 555, 555), vec3(-555, 0, 0), vec3(0, 0, -555), white));
    scene.world.add(std::make_shared<quad>(point3(0, 0, 555), vec3(555, 0, 0), vec3(0, 555, 0), white));

    std::shared_ptr<hittable> box1 = box(point3(0, 0, 0), point3(165, 330, 165), white);
    box1 = std::make_shared<rotate_y>(box1, Angle{15.0});
    box1 = std::make_shared<translate>(box1, vec3(265, 0, 295));

    std::shared_ptr<hittable> box2 = box(point3(0, 0, 0), point3(165, 165, 165), white);
    box2 = std::make_shared<rotate_y>(box2, Angle{-18.0});
    box2 = std::make_shared<translate>(box2, vec3(130, 0, 65));

    scene.world.add(std::make_shared<constant_medium>(box1, 0.01, colour(0, 0, 0)));
    scene.world.add(std::make_shared<constant_medium>(box2, 0.01, colour(1, 1, 1)));

    scene.vfov = 40;
    scene.lookfrom = point3(278, 278, -800);
    scene.lookat = point3(278, 278, 0);
    scene.vup = point3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.background = colour(0, 0, 0);
    return scene;
}

SceneInfo final_scene() {
    SceneInfo scene;

    hittable_list boxes1;
    auto ground = std::make_shared<lambertian>(colour(0.48, 0.83, 0.53));

    int boxes_per_side = 20;
    for (int i = 0; i < boxes_per_side; i += 1) {
        for (int j = 0; j < boxes_per_side; j += 1) {
            auto w = 100.0;
            auto x0 = -1000.0 + i * w;
            auto z0 = -1000.0 + j * w;
            auto y0 = 0.0;
            auto x1 = x0 + w;
            auto y1 = random_double(1, 101);
            auto z1 = z0 + w;

            boxes1.add(box(point3(x0, y0, z0), point3(x1, y1, z1), ground));
        }
    }

    scene.world.add(std::make_shared<bvh_node>(boxes1));

    auto light = std::make_shared<diffuse_light>(colour(7, 7, 7));
    scene.world.add(std::make_shared<quad>(point3(123, 554, 147), vec3(300, 0, 0), vec3(0, 0, 265), light));

    auto center1 = point3(400, 400, 200);
    auto center2 = center1 + vec3(30, 0, 0);
    auto sphere_material = std::make_shared<lambertian>(colour(0.7, 0.3, 0.1));
    scene.world.add(std::make_shared<sphere>(center1, center2, 50, sphere_material));

    scene.world.add(std::make_shared<sphere>(point3(260, 150, 45), 50, std::make_shared<dieletric>(1.5)));
    scene.world.add(std::make_shared<sphere>(point3(0, 150, 145), 50, std::make_shared<metal>(colour(0.8, 0.8, 0.9), 1.0)));

    auto boundary = std::make_shared<sphere>(point3(360, 150, 145), 70, std::make_shared<dieletric>(1.5));
    scene.world.add(boundary);
    scene.world.add(std::make_shared<constant_medium>(boundary, 0.2, colour(0.2, 0.4, 0.9)));

    boundary = std::make_shared<sphere>(point3(0, 0, 0), 5000, std::make_shared<dieletric>(1.5));
    scene.world.add(std::make_shared<constant_medium>(boundary, 0.0001, colour(1, 1, 1)));

    auto emat = std::make_shared<lambertian>(std::make_shared<image_texture>("earthmap.jpg"));
    scene.world.add(std::make_shared<sphere>(point3(400, 200, 400), 100, emat));

    auto pertext = std::make_shared<noise_texture>(0.1);
    scene.world.add(std::make_shared<sphere>(point3(220, 280, 300), 80, std::make_shared<lambertian>(pertext)));

    hittable_list boxes2;
    auto white = std::make_shared<lambertian>(colour(0.73, 0.73, 0.73));
    int ns = 1000;
    for (int j = 0; j < ns; j += 1) {
        boxes2.add(std::make_shared<sphere>(point3::random(0, 165), 10, white));
    }

    scene.world.add(std::make_shared<translate>(std::make_shared<rotate_y>(std::make_shared<bvh_node>(boxes2), Angle{15.0}), vec3(-100, 270, 395)));

    scene.vfov = 40;
    scene.lookfrom = point3(478, 278, -600);
    scene.lookat = point3(278, 278, 0);
    scene.vup = point3(0, 1, 0);
    scene.defocus_angle = 0;
    scene.background = colour(0, 0, 0);
    return scene;
}


std::vector<scene::AvailableScene> scene::GetAvailableScenes() {
  using namespace scene;

  static std::vector<AvailableScene> scenes = {
    AvailableScene{"Random spheres"s, random_spheres},
    AvailableScene{"Two spheres"s, two_spheres},
    AvailableScene{"Earth"s, earth},
    AvailableScene{"Two perlin spheres"s, two_perlin_spheres},
    AvailableScene{"Quads"s, quads},
    AvailableScene{"Simple light"s, simple_light},
    AvailableScene{"Cornell box"s, cornell_box},
    AvailableScene{"Final scene"s, final_scene}
  };

  return scenes;
}
