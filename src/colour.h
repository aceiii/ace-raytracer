#ifndef __COLOUR_H__
#define __COLOUR_H__

#include "pixel.hpp"
#include "vec3.hpp"
#include "vec3_utils.hpp"


using colour = Vec3;

inline colour lerp(double a, const colour& start, const colour& end) {
  using namespace utils::vec3;
  return (1.0 - a) * start + a * end;
}

inline double linear_to_gamma(double linear_component) {
    return sqrt(linear_component);
}

void write_colour(Pixel &out, colour pixel_colour, int samples_per_pixel);

#endif//__COLOUR_H__
