#pragma once
#include "../game/dino/Obstacle.h"
#include <cstddef>
#include <cstdint>
#include <raylib.h>
#include <vector>

struct s_PackedAlphaMask {
  int width = 0;
  int height = 0;
  std::size_t wordsPerRow = 0;

  std::vector<std::uint64_t> data;
};

bool isDinoAndObstacleCollided(const Vector2 playerPosition,
                               const Vector2 playerSize,
                               const std::vector<std::uint8_t> &aMask,
                               const std::vector<Obstacle> &obstacles_);

s_PackedAlphaMask CreatePackedAlphaMask(const std::vector<std::uint8_t> &aMask,
                                        const int width, const int height);

bool CheckPackedIntersection(const s_PackedAlphaMask &mask, const int startX,
                             const int startY, const int endX, const int endY);

bool isDinoAndObstacleCollidedPacked(const Vector2 playerPosition,
                                     const Vector2 playerSize,
                                     const s_PackedAlphaMask &mask,
                                     const std::vector<Obstacle> &obstacles_);
