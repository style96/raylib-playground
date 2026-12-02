#include "src/core/collider.h"

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using playground::CheckCollision;
using playground::ColliderData;

namespace {

int ExpectCollision(const ColliderData &a, const ColliderData &b, bool expected,
                    const char *description) {
  const bool actual = CheckCollision(a, b);

  if (actual == expected) {
    return 0;
  }

  std::cerr << std::boolalpha << description << " — expected " << expected
            << ", got " << actual << '\n';
  return 1;
}

int TestEdgeTouch() {
  const std::vector<std::uint8_t> opaque{1};

  return ExpectCollision({{0, 0, 1, 1}, opaque}, {{1, 0, 1, 1}, opaque}, false,
                         "Rectangles share only an edge");
}

int TestTransparentOverlap() {
  const std::vector<std::uint8_t> dinoMask{0, 1};
  const std::vector<std::uint8_t> opaque{1};

  return ExpectCollision({{0, 0, 2, 1}, dinoMask}, {{0, 0, 1, 1}, opaque},
                         false, "Obstacle overlaps only the transparent pixel");
}

int TestFractionalOverlap() {
  const std::vector<std::uint8_t> dinoMask{0, 1};
  const std::vector<std::uint8_t> opaque{1};

  return ExpectCollision({{0, 0, 2, 1}, dinoMask}, {{0.5f, 0, 1, 1}, opaque},
                         true, "Obstacle partially overlaps the opaque pixel");
}

int TestScaledMasks() {
  const std::vector<std::uint8_t> dinoMask{0, 0, 0, 1};
  const std::vector<std::uint8_t> opaque{1};
  const ColliderData dino{{0, 0, 4, 4}, dinoMask, {2, 2}};
  const ColliderData touching{{1, 2, 1, 1}, opaque};
  const ColliderData overlapping{{2, 2, 0.5f, 0.5f}, opaque, {1, 1}};

  const int edge = ExpectCollision(dino, touching, false,
                                  "Scaled opaque pixel shares only an edge");
  const int overlap =
      ExpectCollision(dino, overlapping, true, "Scaled opaque pixels overlap");
  const int reversed =
      ExpectCollision(overlapping, dino, true, "Scaled collision is symmetric");
  return edge || overlap || reversed;
}

int TestInvalidMask() {
  const std::vector<std::uint8_t> emptyMask{};
  const std::vector<std::uint8_t> shortMask{1};
  const std::vector<std::uint8_t> validMask{1, 1};
  const ColliderData valid{{0, 0, 2, 1}, validMask};

  const int emptyResult =
      ExpectCollision({{0, 0, 2, 1}, emptyMask}, valid, false, "Empty mask");

  const int shortResult = ExpectCollision({{0, 0, 2, 1}, shortMask}, valid,
                                          false, "Mask has one of two pixels");

  return emptyResult || shortResult;
}

} // namespace

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: collider_test "
                 "<edge_touch|transparent|fractional|invalid_mask>\n";
    return 1;
  }

  const std::string testCase = argv[1];

  if (testCase == "edge_touch") {
    return TestEdgeTouch();
  }
  if (testCase == "transparent") {
    return TestTransparentOverlap();
  }
  if (testCase == "fractional") {
    const int fractional = TestFractionalOverlap();
    const int scaled = TestScaledMasks();
    return fractional || scaled;
  }
  if (testCase == "invalid_mask") {
    return TestInvalidMask();
  }

  std::cerr << "Unknown test case: " << testCase << '\n';
  return 1;
}
