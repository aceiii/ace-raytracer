#include "random.hpp"


Random::Random(unsigned int seed)
  : generator_{seed}
{
}

int Random::NextInt(int min, int max) {
  return std::uniform_int_distribution<int>{min, max}(generator_);
}

float Random::NextFloat(float min, float max) {
  return std::uniform_real_distribution<float>{min, max}(generator_);
}

double Random::NextDouble(double min, double max) {
  return std::uniform_real_distribution<double>{min, max}(generator_);
}

Random& Random::Shared() {
  static Random random{};
  return random;
}
