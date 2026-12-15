#pragma once

#include "../../core/math_types.h"
#include <array>

enum class ScreenState { Menu = 0, Playing = 1, GameOver = 2 };
enum class DinoPose { Idle = 0, RunLeft = 1, RunRight = 2, Jump = 3, Dead = 4 };

// A complete view of one frame. It can be copied without the game simulation.
struct DinoFrame {
  static constexpr int maxObstacles = 16;
  int width{};
  int height{};
  int groundY{};
  int score{};
  int difficulty{};
  ScreenState screen{};
  DinoPose pose{};
  playground::Rect dino{};
  int obstacleCount{};
  std::array<playground::Rect, maxObstacles> obstacles{};
};
