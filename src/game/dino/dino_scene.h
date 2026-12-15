#pragma once

#include "dino_game.h"

struct DinoScene {
  ScreenState state{};
  int difficulty = 1;
  int score = 0;
  playground::Rect dino{};
  std::vector<playground::Rect> obstacles;
};

inline DinoScene CaptureScene(const DinoGame &game) {
  DinoScene scene{game.GetScreenState(), game.GetDifficultyLevel(),
                  game.GetScore(), game.GetDinoBounds(), {}};
  scene.obstacles.reserve(game.GetObstacles().size());
  for (const auto &obstacle : game.GetObstacles()) {
    scene.obstacles.push_back(obstacle.getBounds());
  }
  return scene;
}
