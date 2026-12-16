#ifndef __MATERIAL_H__
#define __MATERIAL_H__

#include "colour.hpp"
#include "ray.hpp"
#include "point3.hpp"
#include "random.hpp"

#include "hittable.h"
#include "texture.h"

#include <algorithm>
#include <memory>


class hit_record;

class material {
public:
  virtual ~material() = default;

  virtual Colour emitted(double u, double v, const Point3& p) const {
    return {};
  }

  virtual bool scatter(const Ray& r_in, const hit_record& rec, Colour &attenuation, Ray& scattered) const = 0;

  // for drawing to viewport
  virtual Colour get_colour() const = 0;
};

class lambertian : public material {
public:
  lambertian(const Colour& a) : albedo(std::make_shared<solid_colour>(a.ToVec3())), col(a) {}
  lambertian(std::shared_ptr<texture> a) : albedo(a) {
    // sample colours from texture to generate a single averaged colour
    int samples = 1000;
    Point3 p(0, 0, 0);
    for (int i = 0; i < samples; i += 1) {
      col = col + Colour::FromVec3(albedo->value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p));
    }
    col = col / samples;
  }

  bool scatter(const Ray& r_in, const hit_record& rec, Colour &attenuation, Ray& scattered) const override {
    auto scatter_direction = rec.normal + Vec3::RandomInUnitVector();

    // prevent issues when normal and random vector from being opposites otherwise bad happens
    if (scatter_direction.IsNearZero()) {
      scatter_direction = rec.normal;
    }

    scattered = Ray(rec.p, scatter_direction, r_in.GetTime());
    attenuation = Colour::FromVec3(albedo->value(rec.u, rec.v, rec.p));
    return true;
  }

  Colour get_colour() const override {
    return col;
  }

private:
  std::shared_ptr<texture> albedo;
  Colour col;
};

class metal : public material {
public:
  metal(const Colour& a, double f): albedo(a), fuzz(f < 1 ? f : 1) {};

  bool scatter(const Ray& r_in, const hit_record& rec, Colour& attenuation, Ray& scattered) const override {
    auto reflected = Vec3::Reflect(Vec3::UnitVector(r_in.GetDirection()), rec.normal);
    scattered = Ray(rec.p, reflected + fuzz * Vec3::RandomInUnitSphere(), r_in.GetTime());
    attenuation = albedo;
    return Vec3::Dot(scattered.GetDirection(), rec.normal) > 0;
  }

  Colour get_colour() const override {
    return albedo;
  }

private:
  Colour albedo;
  double fuzz;
};

class dieletric : public material {
public:
  dieletric(double index_of_refraction) : ir(index_of_refraction) {}

  bool scatter(const Ray& r_in, const hit_record& rec, Colour& attenuation, Ray& scattered) const override {
    attenuation = Colour(1.0, 1.0, 1.0, 1.0);
    double refraction_ratio = rec.front_face ? (1.0 /ir) : ir;

    Vec3 unit_direction = Vec3::UnitVector(r_in.GetDirection());
    double cos_theta = fmin(Vec3::Dot(-unit_direction, rec.normal), 1.0);
    double sin_theta = sqrt(1.0 - cos_theta * cos_theta);

    bool cannot_refract = refraction_ratio * sin_theta > 1.0;
    Vec3 direction;

    if (cannot_refract || reflectance(cos_theta, refraction_ratio) > Random::Shared().NextDouble()) {
      direction = Vec3::Reflect(unit_direction, rec.normal);
    } else {
      direction = Vec3::Refract(unit_direction, rec.normal, refraction_ratio);
    }

    scattered = Ray(rec.p, direction, r_in.GetTime());
    return true;
  }

  Colour get_colour() const override {
    return Colour { 0.5, 0.4, 0.6, 10 };
  }

private:
  double ir; // index of refraction

  static double reflectance(double cosine, double ref_idx) {
    // use Schlick's approximation for reflectance
    auto r0 = (1 - ref_idx) / (1 + ref_idx);
    r0 = r0 * r0;
    return r0 + (1 - r0) * pow(1 - cosine, 5);
  }
};

class diffuse_light : public material {
public:
    diffuse_light(std::shared_ptr<texture> a) : emit(a) {
      set_colour();
    }

    diffuse_light(Colour c) : emit(std::make_shared<solid_colour>(c.ToVec3())), col(c) {}

    bool scatter(const Ray& r_in, const hit_record& rec, Colour& attenuation, Ray& scattered) const override {
      return false;
    }

    Colour emitted(double u, double v, const Point3& p) const override {
      return Colour::FromVec3(emit->value(u, v, p));
    }

    Colour get_colour() const override {
      return col;
    }

private:
    std::shared_ptr<texture> emit;
    Colour col;

    void set_colour() {
      // sample colours from texture to generate a single averaged colour
      int samples = 1000;
      Point3 p(0, 0, 0);
      for (int i = 0; i < samples; i += 1) {
        col = col + Colour::FromVec3(emit->value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p));
      }
      col = Colour(
        std::clamp(col.r / static_cast<double>(samples), 0.0, 1.0),
        std::clamp(col.g / static_cast<double>(samples), 0.0, 1.0),
        std::clamp(col.b / static_cast<double>(samples), 0.0, 1.0),
        1.0
      );
    }
};

class isotropic : public material {
public:
    isotropic(Colour c) : albedo(std::make_shared<solid_colour>(c.ToVec3())), col(c) {}
    isotropic(std::shared_ptr<texture> a) : albedo(a) {
      // sample colours from texture to generate a single averaged colour
      int samples = 1000;
      Point3 p(0, 0, 0);
      for (int i = 0; i < samples; i += 1) {
          col = col + Colour::FromVec3(albedo->value(Random::Shared().NextDouble(0, 1), Random::Shared().NextDouble(0, 1), p));
      }
      col = col / samples;
    }

    bool scatter(const Ray& r_in, const hit_record& rec, Colour& attenuation, Ray& scattered) const override {
      scattered = Ray(rec.p, Vec3::RandomInUnitVector(), r_in.GetTime());
      attenuation = Colour::FromVec3(albedo->value(rec.u, rec.v, rec.p));
      return true;
    }

    Colour get_colour() const override {
      return col;
    }

private:
  std::shared_ptr<texture> albedo;
  Colour col;
};

#endif//__MATERIAL_H__
