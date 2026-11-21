#pragma once
#include "raylib.h"
#include <cstddef>

namespace windowConfig {
constexpr int width = 1280;
constexpr int height = 720;
constexpr int targetFPS = 60;
constexpr const char *title = "Raylib-Playground";
} // namespace windowConfig

struct GameConfig {
  static constexpr std::size_t max_obstacles = 8;
};
