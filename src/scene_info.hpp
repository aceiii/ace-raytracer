#pragma once

#include "angle.hpp"

#include "colour.h"
#include "hittable_list.h"
#include "vec3.hpp"


struct SceneInfo {
    hittable_list world;
    Angle vfov{20.0};
    point3 lookfrom = point3(1, 0, 1);
    point3 lookat = point3(0, 0, 0);
    Vec3 vup = Vec3(0, 1, 0);
    Angle defocus_angle{0.0};
    double focus_dist = 10;
    colour background = { 0.5, 0.5, 0.5 };
};
