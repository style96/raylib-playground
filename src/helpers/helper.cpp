// Random float in [min, max].
#include <random>
float RandFloat(float minVal, float maxVal) {
  if (maxVal < minVal) {
    std::swap(minVal, maxVal);
  }

  // Seed once and reuse the generator across calls
  static std::random_device rd;
  static std::mt19937 gen(rd());

  std::uniform_real_distribution<float> dist(minVal, maxVal);
  return dist(gen);
}