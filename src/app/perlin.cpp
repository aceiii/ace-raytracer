#include "perlin.hpp"
#include "../core/random.hpp"


Perlin::Perlin() {
  ranvec_ = new Vec3[kPointCount];
  for (int i = 0; i < kPointCount; i += 1) {
    ranvec_[i] = Vec3::UnitVector(Vec3::Random(-1, 1));
  }

  perm_x_ = PerlinGeneratePerm();
  perm_y_ = PerlinGeneratePerm();
  perm_z_ = PerlinGeneratePerm();
}

Perlin::~Perlin() {
  delete[] ranvec_;
  delete[] perm_x_;
  delete[] perm_y_;
  delete[] perm_z_;
}

double Perlin::Noise(const Point3& p) const {
  auto u = p.x - floor(p.x);
  auto v = p.y - floor(p.y);
  auto w = p.z - floor(p.z);

  auto i = static_cast<int>(floor(p.x));
  auto j = static_cast<int>(floor(p.y));
  auto k = static_cast<int>(floor(p.z));

  Vec3 c[2][2][2];

  for (int di = 0; di < 2; di += 1) {
    for (int dj = 0; dj < 2; dj += 1) {
      for (int dk = 0; dk < 2; dk += 1) {
        c[di][dj][dk] = ranvec_[
          perm_x_[(i + di) & 255] ^
          perm_y_[(j + dj) & 255] ^
          perm_z_[(k + dk) & 255]
        ];
      }
    }
  }

  return PerlinInterp(c, u, v, w);
}

double Perlin::Turb(const Point3& p, int depth) const {
  double accum = 0.0;
  double weight = 1.0;
  Vec3 temp_p = p.ToVec3();

  for (int i = 0; i < depth; i += 1) {
    accum += weight * Noise(Point3::FromVec3(temp_p));
    weight *= 0.5;
    temp_p *= 2.0;
  }

  return std::abs(accum);
}

int* Perlin::PerlinGeneratePerm() {
  auto p = new int[kPointCount];

  for (int i = 0; i < kPointCount; i += 1) {
    p[i] = i;
  }

  Permute(p, kPointCount);

  return p;
}

void Perlin::Permute(int* p, int n) {
  for (int i = n-1; i > 0; i -= 1) {
    int target = Random::Shared().NextInt(0, i);
    int tmp = p[i];
    p[i] = p[target];
    p[target] = tmp;
  }
}

double Perlin::TrilinearInterp(double c[2][2][2], double u, double v, double w) {
  double accum = 0.0;

  for (int i = 0; i < 2; i += 1) {
    for (int j = 0; j < 2; j += 1) {
      for (int k = 0; k < 2; k += 1) {
        accum += (i*u + (1-i) * (1-u)) *
                  (j*v + (1-j) * (1-v)) *
                  (k*w + (1-k) * (1-w)) *
                  c[i][j][k];
      }
    }
  }

  return accum;
}

double Perlin::PerlinInterp(Vec3 c[2][2][2], double u, double v, double w) {
  // hermite cubic rounding to smooth trilinear interp
  auto uu = u * u * (3 - 2 * u);
  auto vv = v * v * (3 - 2 * v);
  auto ww = w * w * (3 - 2 * w);

  double accum = 0;

  for (int i = 0; i < 2; i += 1) {
    for (int j = 0; j < 2; j += 1) {
      for (int k = 0; k < 2; k += 1) {
        Vec3 weight_v(u - i, v - j, w - k);
        accum += (i * uu + (1 - i) * (1 - uu)) *
                  (j * vv + (1 - j) * (1 - vv)) *
                  (k * ww + (1 - k) * (1 - ww)) *
                  Vec3::Dot(c[i][j][k], weight_v);
      }
    }
  }

  return accum;
}
