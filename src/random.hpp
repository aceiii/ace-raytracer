#pragma once

#include <algorithm>
#include <numeric>
#include <random>


class Random {
public:
  Random(unsigned int seed = std::random_device{}());

  int NextInt(int min = 0, int max = std::numeric_limits<int>::max());
  float NextFloat(float min = 0.0f, float max = 1.0f);
  double NextDouble(double min = 0.0, double max = 1.0);

  template <typename T>
  void Shuffle(T& container) {
    std::ranges::shuffle(container, generator_);
  }

  static Random& Shared();

private:
  std::mt19937_64 generator_;
};
