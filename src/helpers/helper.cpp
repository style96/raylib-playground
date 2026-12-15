// Random float in [min, max].
#include <random>

#ifdef ESP_PLATFORM
#include "esp_random.h"
#endif
float RandFloat(float minVal, float maxVal) {
  if (maxVal < minVal) {
    std::swap(minVal, maxVal);
  }

  // Seed once and reuse the generator across calls
#ifdef ESP_PLATFORM
  static std::mt19937 gen(esp_random());
#else
  static std::random_device rd;
  static std::mt19937 gen(rd());
#endif

  std::uniform_real_distribution<float> dist(minVal, maxVal);
  return dist(gen);
}