#include "app/draw_options.hpp"
#include "app/raytracing/hittable/bvh_node.hpp"
#include "app/raytracing/hittable/constant_medium.hpp"
#include "app/raytracing/hittable/hittable.hpp"
#include "app/raytracing/hittable/translate.hpp"
#include "app/raytracing/hittable/quad.hpp"
#include "app/raytracing/hittable/rotate_y.hpp"
#include "app/raytracing/hittable/sphere.hpp"
#include "app/raytracing/material/material.hpp"
#include "extern/raylib_namespaced.hpp"
#include "core/ray.hpp"
#include "core/vec3.hpp"

#include <spdlog/spdlog.h>


using namespace raylib;

void BvhNode::Draw(const DrawOptions& options) const {
  left_->Draw(options);
  right_->Draw(options);

  if (options.enable_debug) {
    auto width = static_cast<float>(bbox_.x.Size());
    auto height = static_cast<float>(bbox_.y.Size());
    auto length = static_cast<float>(bbox_.z.Size());

    Vector3 pos {
      static_cast<float>(bbox_.x.min) + (width / 2),
      static_cast<float>(bbox_.y.min) + (height / 2),
      static_cast<float>(bbox_.z.min) + (length / 2),
    };

    DrawCubeWires(pos, width, height, length, RAYWHITE);
  }
}

void Quad::Draw(const DrawOptions& options) const {
  Colour mat_col = mat_->GetColour();
  raylib::Color col {
    static_cast<uint8_t>(mat_col.r * 255.999),
    static_cast<uint8_t>(mat_col.g * 255.999),
    static_cast<uint8_t>(mat_col.b * 255.999),
    255,
  };

  auto a = Q_;
  auto b = Q_ + u_;
  auto c = Q_ + v_;
  auto d = Q_ + u_ + v_;

  Vector3 points[4] = {
    { static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z) },
    { static_cast<float>(b.x), static_cast<float>(b.y), static_cast<float>(b.z) },
    { static_cast<float>(c.x), static_cast<float>(c.y), static_cast<float>(c.z) },
    { static_cast<float>(d.x), static_cast<float>(d.y), static_cast<float>(d.z) },
  };

  DrawTriangleStrip3D(points, 4, col);
}

void Sphere::Draw(const DrawOptions& options) const {
  raylib::Vector3 ctr {
    static_cast<float>(center1_.x),
    static_cast<float>(center1_.y),
    static_cast<float>(center1_.z)
  };

  Colour c = mat_->GetColour();
  raylib::Color col {
    static_cast<uint8_t>(c.r * 255.999),
    static_cast<uint8_t>(c.g * 255.999),
    static_cast<uint8_t>(c.b * 255.9999),
    255,
  };

  int rings = 10;
  int slices = 10;

  if (radius_ > 99) {
    rings = 20;
    slices = 20;
  }

  if (radius_ > 499) {
    rings = 40;
    slices = 40;
  }

  raylib::DrawSphereEx(ctr, radius_, rings, slices, col);

  if (options.enable_debug) {
    Vector3 size {
      static_cast<float>(bbox_.x.Size()),
      static_cast<float>(bbox_.y.Size()),
      static_cast<float>(bbox_.z.Size()),
    };

    spdlog::trace("Drawing bbox at ({:0.2f},{:0.2f},{:0.2f}) with sides of size ({:0.2f},{:0.2f},{:0.2f})", ctr.x, ctr.y, ctr.z, size.x, size.y, size.z);

    raylib::DrawCubeWiresV(ctr, size, raylib::MAROON);
  }
}

void ConstantMedium::Draw(const DrawOptions& options) const {
  boundary_->Draw(options);
}

void Translate::Draw(const DrawOptions& options) const {
  raylib::rlPushMatrix();
  raylib::rlTranslatef(
    static_cast<float>(offset_.x()),
    static_cast<float>(offset_.y()),
    static_cast<float>(offset_.z())
  );
  object_->Draw(options);
  raylib::rlPopMatrix();
}

void RotateY::Draw(const DrawOptions& options) const {
  raylib::rlPushMatrix();
  raylib::rlRotatef(angle_.degrees, 0, 1, 0);
  object->Draw(options);
  raylib::rlPopMatrix();
}
