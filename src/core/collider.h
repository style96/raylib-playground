#pragma once
#include "math_types.h"
#include <cstdint>
#include <vector>

namespace playground {

struct ColliderData {
  Rect bounds;
  const std::vector<std::uint8_t> &alphaMask;
  Vec2 maskSize{}; // Defaults to one mask pixel per world unit.
};
bool IsValidCollider(const ColliderData &collider);
bool CheckCollision(const ColliderData &a, const ColliderData &b);

/*
struct s_PackedAlphaMask {
  int width = 0;
  int height = 0;
  std::size_t wordsPerRow = 0;

  std::vector<std::uint64_t> data;
};
s_PackedAlphaMask CreatePackedAlphaMask(const std::vector<std::uint8_t> &aMask,
                                        const int width, const int height);
bool CheckPackedIntersection(const s_PackedAlphaMask &mask, const int startX,
                             const int startY, const int endX, const int endY);
bool isDinoAndObstacleCollided(const playground::Vec2 playerPosition,
const playground::Vec2 playerSize,
const std::vector<std::uint8_t> &aMask,
const std::vector<Obstacle> &obstacles_);

bool isDinoAndObstacleCollidedPacked(const playground::Vec2 playerPosition,
const playground::Vec2 playerSize,
const s_PackedAlphaMask &mask,
const std::vector<Obstacle> &obstacles_);
                                */
} // namespace playground
