#include "colour.h"
#include "interval.h"

void write_colour(Pixel &out, colour pixel_colour, int samples_per_pixel) {
  double scale = 1.0 / samples_per_pixel;

  double r = linear_to_gamma(pixel_colour.x() * scale);
  double g = linear_to_gamma(pixel_colour.y() * scale);
  double b = linear_to_gamma(pixel_colour.z() * scale);

  static const interval intensity(0.0, 0.99999);

  out.r = static_cast<int>(256 * intensity.clamp(r));
  out.g = static_cast<int>(256 * intensity.clamp(g));
  out.b = static_cast<int>(256 * intensity.clamp(b));
  out.a = 255;
}
