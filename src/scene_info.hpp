#pragma once

#include "angle.hpp"
#include "colour.hpp"
#include "vec3.hpp"

#include "hittable_list.h"


struct SceneInfo {
    hittable_list world;
    Angle vfov{20.0};
    Point3 lookfrom = Point3(1, 0, 1);
    Point3 lookat = Point3(0, 0, 0);
    Vec3 vup = Vec3(0, 1, 0);
    Angle defocus_angle{0.0};
    double focus_dist = 10;
    Colour background = { 0.5, 0.5, 0.5, 1.0 };
};
