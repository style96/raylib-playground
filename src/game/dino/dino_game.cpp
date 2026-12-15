#include "dino_game.h"
#include "../../core/collider.h"
#include "../../helpers/helper.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <limits>

namespace {
constexpr double scoreIntervalSeconds = 0.5;
constexpr float difficultyDecreaseIntervalSeconds = 8.0f;

struct SpawnIntervalRange {
  float minSeconds;
  float maxSeconds;
};

constexpr SpawnIntervalRange spawnIntervals[] = {
    {0.9f, 1.6f},
    {0.8f, 1.4f},
    {0.6f, 1.1f},
};
} // namespace

DinoGame::DinoGame(GameConfig config) { config_ = config; }

const std::vector<Obstacle> &DinoGame::GetObstacles() const {
  return obstacles_;
}

ScreenState DinoGame::GetScreenState() const { return state_; }

int DinoGame::GetDifficultyLevel() const { return difficultyLevel_; }

int DinoGame::GetScore() const { return score; }

const playground::Rect DinoGame::GetDinoBounds() const {
  return dino_.getBounds();
}

DinoFrame DinoGame::CaptureFrame(int width, int height, int groundY,
                                 std::uint64_t elapsedMs) const {
  DinoFrame frame{
      .width = width,
      .height = height,
      .groundY = groundY,
      .score = GetScore(),
      .difficulty = GetDifficultyLevel(),
      .screen = GetScreenState(),
      .dino = GetDinoBounds(),
  };
  if (frame.screen == ScreenState::GameOver) {
    frame.pose = DinoPose::Dead;
  } else if (frame.screen == ScreenState::Playing) {
    constexpr int runStepMs = 120;
    if (frame.dino.y < groundY - frame.dino.height) {
      frame.pose = DinoPose::Jump;
    } else {
      frame.pose = elapsedMs / runStepMs % 2 == 0 ? DinoPose::RunLeft
                                                 : DinoPose::RunRight;
    }
  }
  for (const auto &obstacle : obstacles_) {
    if (frame.obstacleCount == DinoFrame::maxObstacles) {
      break;
    }
    frame.obstacles[frame.obstacleCount++] = obstacle.getBounds();
  }
  return frame;
}

void DinoGame::Update(float dt, bool enterPressed, bool jumpPressed,
                      float worldWidth, float groundY, bool blinkDetected,
                      bool downPressed) {

  if (!std::isfinite(dt) || dt < 0.0f) {
    return;
  }

  switch (state_) {
  case ScreenState::Menu:
  case ScreenState::GameOver:
    if (enterPressed) {
      StartRound(worldWidth, groundY);
    }
    break;

  case ScreenState::Playing:
    dino_.update(dt, jumpPressed, groundY, downPressed);
    UpdateObstacles(dt, worldWidth, groundY);
    scoreElapsedSeconds_ += dt;
    if (blinkDetected) {
      AdjustDifficulty(+1);
      elapsedSecondsEyesOpen = 0.0f;
    } else {
      elapsedSecondsEyesOpen += dt;
      if (elapsedSecondsEyesOpen >= difficultyDecreaseIntervalSeconds) {
        AdjustDifficulty(-1);
        elapsedSecondsEyesOpen = 0.0f;
      }
    }
    if (CheckDinoCollision()) {
      state_ = ScreenState::GameOver;
    }
    if (scoreElapsedSeconds_ >= scoreIntervalSeconds) {
      const double points =
          std::floor(scoreElapsedSeconds_ / scoreIntervalSeconds);
      const double remainingPoints = std::numeric_limits<int>::max() - score;
      score += static_cast<int>(std::min(points, remainingPoints));
      scoreElapsedSeconds_ -= points * scoreIntervalSeconds;
    }
    break;
  }
}

void DinoGame::StartRound(float worldWidth, float groundY) {
  constexpr float dinoStartFraction = 0.10f;
  const float startX = worldWidth * dinoStartFraction;
  if (!dino_.Reset(startX, groundY)) {
    return;
  }
  obstacles_.clear();

  spawnTimer_ = 0.0f;
  spawnInterval_ = firstSpawnInterval_;
  difficultyLevel_ = initialDifficulty;
  score = 0;
  scoreElapsedSeconds_ = 0.0;
  elapsedSecondsEyesOpen = 0.0f;
  state_ = ScreenState::Playing;
}

void DinoGame::UpdateObstacles(float dt, float worldWidth, float groundY) {
  for (auto &obstacle : obstacles_) {
    obstacle.update(dt);
  }

  std::erase_if(obstacles_,
                [](const Obstacle &obstacle) { return !obstacle.isActive(); });

  spawnTimer_ += dt;
  if (spawnTimer_ >= spawnInterval_) {
    spawnTimer_ -= spawnInterval_;

    auto &obstacle = obstacles_.emplace_back(config_);
    obstacle.Spawn(worldWidth, groundY);

    const auto &range = spawnIntervals[difficultyLevel_ - initialDifficulty];
    spawnInterval_ = RandFloat(range.minSeconds, range.maxSeconds);
  }
}

bool DinoGame::CheckDinoCollision() {
  const auto dinoCollider = dino_.GetCollider();
  for (const auto &obstacle : obstacles_) {
    const playground::ColliderData obstacleCollider{obstacle.getBounds(),
                                                    obstacle.GetAlphaMask()};
    if (playground::CheckCollision(dinoCollider, obstacleCollider)) {
      return true;
    }
  }
  return false;
}

void DinoGame::AdjustDifficulty(int delta) {
  constexpr int maxDifficulty =
      initialDifficulty + static_cast<int>(std::size(spawnIntervals)) - 1;
  difficultyLevel_ =
      std::clamp(difficultyLevel_ + delta, initialDifficulty, maxDifficulty);
}

void DinoGame::SetDinoSpriteData(playground::Vec2 sourceSize,
                                 const std::vector<std::uint8_t> &mask,
                                 float scale) {
  dino_.SetSpriteData(sourceSize, mask, scale);
}
