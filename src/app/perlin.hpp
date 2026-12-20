#pragma once

#include "../core/point3.hpp"


class Perlin {
public:
  Perlin();
  ~Perlin();

  double Noise(const Point3& p) const;
  double Turb(const Point3& p, int depth = 7) const;

private:
  static const int kPointCount = 256;

  static int* PerlinGeneratePerm();
  static void Permute(int* p, int n);
  static double TrilinearInterp(double c[2][2][2], double u, double v, double w);
  static double PerlinInterp(Vec3 c[2][2][2], double u, double v, double w);

  Vec3* ranvec_;
  int* perm_x_;
  int* perm_y_;
  int* perm_z_;

};
