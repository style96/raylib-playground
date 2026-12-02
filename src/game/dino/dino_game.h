#pragma once

#include "Dino.h"
#include "Obstacle.h"
#include <vector>

enum class ScreenState { Menu, Playing, GameOver };

class DinoGame {
private:
  void StartRound(float groundY);
  void UpdateObstacles(float dt, float screenWidth, float groundY);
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
  const std::vector<Obstacle> &GetObstacles() const;
  const ScreenState GetScreenState() const;
  const int GetDifficultyLevel() const;
  const int GetScore() const;
  const playground::Rect GetDinoBounds() const;
  void Update(float dt, bool enterPressed, bool jumpPressed, float screenWidth,
              float groundY, bool blinkDetected, bool downPressed);
  void SetDinoSpriteData(playground::Vec2 size,
                         const std::vector<std::uint8_t> &mask);
};
