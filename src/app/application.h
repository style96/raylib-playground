#pragma once
#include "../input/blink_source.h"
#include "Cactus.h"
#include "Dino.h"
#include "Obstacle.h"
#include "app_config.h"
#include "raylib.h"
#include <memory>
#include <vector>

class Application {
private:
  BlinkSource &blinkSource_;
  std::unique_ptr<Dino> dino;
  std::vector<std::unique_ptr<Obstacle>> obstacles;
  enum class ScreenState { STATE_MENU, STATE_PLAYING, STATE_GAME_OVER };
  ScreenState game_state_ = ScreenState::STATE_MENU;
  void StartRound();
  float spawnTimer = 0.0f;
  float spawnInterval = 2.0f;

public:
  explicit Application(BlinkSource &blinkSource);
  void DrawGroundLine(Color color);
  void DrawPlayer(Color color);
  void DrawObstacles(Color color);
  void UpdateObstacles(float dt);
  bool CheckCollision();
  void Run();
};
