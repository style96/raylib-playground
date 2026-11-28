#pragma once

#include "Dino.h"
#include "Obstacle.h"

#include <vector>

class DinoGame {
private:
  enum class ScreenState { Menu, Playing, GameOver };

  void StartRound(float groundY);
  void UpdateObstacles(float dt, float screenWidth, float groundY);
  bool CheckCollision();
  bool CheckDinoCollision();
  void AdjustDifficulty(int delta);
  ScreenState state_ = ScreenState::Menu;
  Dino dino_;
  std::vector<Obstacle> obstacles_;

  static constexpr float firstSpawnInterval_ = 2.0f;
  float spawnTimer_ = 0.0f;
  float spawnInterval_ = firstSpawnInterval_;
  int difficultyLevel_ = 1;
  float elapsedSecondsEyesOpen = 0.0f;
  int score = 0;
  float elapsedSeconds = 0;

public:
  void Update(float dt, bool enterPressed, bool jumpPressed, float screenWidth,
              float groundY, bool blinkDetected, bool downPressed);
  void Draw(float screenWidth, float groundY, float screenHeight);
  void drawMenu() const;
  void drawWorld(float screenWidth, float groundY);
  void drawHud() const;
  void drawGameOverOverlay(float screenWidth, float screenHeight) const;
  void LoadAssets();
  void UnloadAssets();
};
