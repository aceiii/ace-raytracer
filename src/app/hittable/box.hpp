#pragma once

#include "app/hittable/hittable_list.hpp"
#include "app/material/material.hpp"
#include "core/point3.hpp"

#include <memory>


std::shared_ptr<HittableList> Box(const Point3& a, const Point3& b, std::shared_ptr<Material> mat);
