#pragma once

#include "Dino.h"
#include "Obstacle.h"
#include "dino_frame.h"
#include <vector>

class DinoGame {
private:
  void StartRound(float worldWidth, float groundY);
  void UpdateObstacles(float dt, float worldWidth, float groundY);
  bool CheckDinoCollision();
  void AdjustDifficulty(int delta);
  ScreenState state_ = ScreenState::Menu;
  Dino dino_;
  std::vector<Obstacle> obstacles_;
  GameConfig config_;

  static constexpr float firstSpawnInterval_ = 2.0f;
  static constexpr int initialDifficulty = 1;
  static constexpr float defaultDinoScale = 1.0f;
  float spawnTimer_ = 0.0f;
  float spawnInterval_ = firstSpawnInterval_;
  int difficultyLevel_ = initialDifficulty;
  float elapsedSecondsEyesOpen = 0.0f;
  int score = 0;
  double scoreElapsedSeconds_ = 0.0;

public:
  DinoGame(GameConfig config);
  const std::vector<Obstacle> &GetObstacles() const;
  ScreenState GetScreenState() const;
  int GetDifficultyLevel() const;
  int GetScore() const;
  const playground::Rect GetDinoBounds() const;
  DinoFrame CaptureFrame(int width, int height, int groundY,
                         std::uint64_t elapsedMs) const;
  void Update(float dt, bool enterPressed, bool jumpPressed, float worldWidth,
              float groundY, bool blinkDetected, bool downPressed);
  void SetDinoSpriteData(playground::Vec2 size,
                         const std::vector<std::uint8_t> &mask,
                         float scale = defaultDinoScale);
};
