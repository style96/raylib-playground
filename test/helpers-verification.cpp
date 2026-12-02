#include "src/helpers/helper.h"
#include <iostream>
#include <string>

int TestRandFloatInRange() {
  const float value = RandFloat(0.9f, 1.6f);
  if (!(value >= 0.9f && value <= 1.6f)) {
    std::cerr << "Expected a value in [0.9, 1.6], got " << value << '\n';
    return 1;
  }
  return 0;
}

int TestRandFloatSameBounds() {
  const float sameBounds = RandFloat(2.0f, 2.0f);
  if (sameBounds != 2.0f) {
    std::cerr << "Expected 2.0 when both bounds are 2.0, got " << sameBounds
              << '\n';
    return 1;
  }
  return 0;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: cpp_test <in_range|same_bounds>\n";
    return 1;
  }

  const std::string testCase = argv[1];
  if (testCase == "in_range") {
    return TestRandFloatInRange();
  }
  if (testCase == "same_bounds") {
    return TestRandFloatSameBounds();
  }

  std::cerr << "Unknown test case: " << testCase << '\n';
  return 1;
}
