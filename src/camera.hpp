#pragma once

#include "constants.hpp"
#include "vec3.hpp"
#include "vec3_utils.hpp"

#include "rtweekend.h"
#include "colour.h"
#include "hittable.h"
#include "material.h"
#include "bitmap.h"
#include "timing.h"

#include <thread>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/bundled/color.h>
#include <taskflow/taskflow.hpp>


struct Chunk {
    int x1;
    int y1;
    int x2;
    int y2;
};

struct Dimensions {
    int width;
    int height;
};

class Camera {
public:
    double  aspect_ratio = 1.0;
    int     image_width = 100;
    int     samples_per_pixel = 10;
    int     max_depth = 10;
    colour background;

    Angle vfov{90.0};
    point3 lookfrom = point3(0, 0, -1); // center_ of Camera
    point3 lookat = point3(0, 0, 0); // target
    Vec3 vup = Vec3(0, 1, 0); // Camera-relative "up" GetDirection

    Angle defocus_angle{0.0}; // variation of angle of rays through each pixel
    double focus_dist = 10; // distance from Camera lookfrom to perfect focus

    void Initialize();
    void Render(const hittable& world, tf::Subflow& subflow, bitmap& out_bmp);
    void Cancel();
    bool IsRendering() const;
    bool IsComplete() const;
    Dimensions GetImageDimensions() const;

private:
    colour RayColour(const Ray& r, int depth, const hittable& world) const;
    Ray GetRay(int i, int j) const;
    point3 DefocusDiskSample() const;
    Vec3 PixelSampleSquare() const;

    int     image_height_;
    point3  center_;
    point3  pixel00_loc_;
    Vec3    pixel_delta_u_;
    Vec3    pixel_delta_v_;
    Vec3    u_, v_, w_; // Camera frame basis vectors
    Vec3    defocus_disk_u_;
    Vec3    defocus_disk_v_;

    bool stopped_ = true;
    bool done_ = false;

};
