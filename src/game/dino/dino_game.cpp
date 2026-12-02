#include "dino_game.h"
#include "../../core/collider.h"
#include "../../helpers/helper.h"
#include <algorithm>

const std::vector<Obstacle> &DinoGame::GetObstacles() const {
  return obstacles_;
}

const ScreenState DinoGame::GetScreenState() const { return state_; }

const int DinoGame::GetDifficultyLevel() const { return difficultyLevel_; }

const int DinoGame::GetScore() const { return score; }

const playground::Rect DinoGame::GetDinoBounds() const {
  return dino_.getBounds();
}

void DinoGame::Update(float dt, bool enterPressed, bool jumpPressed,
                      float screenWidth, float groundY, bool blinkDetected,
                      bool downPressed) {
  switch (state_) {
  case ScreenState::Menu:
  case ScreenState::GameOver:
    if (enterPressed) {
      StartRound(groundY);
    }
    break;

  case ScreenState::Playing:
    dino_.update(dt, jumpPressed, groundY, downPressed);
    UpdateObstacles(dt, screenWidth, groundY);
    elapsedSeconds += dt;
    if (blinkDetected) {
      AdjustDifficulty(+1);
      elapsedSecondsEyesOpen = 0.0f;
    } else {
      elapsedSecondsEyesOpen += dt;
      if (elapsedSecondsEyesOpen >= 8.0f) {
        /*after 8 seconds lower siffuculty */
        AdjustDifficulty(-1);
        elapsedSecondsEyesOpen = 0.0f;
      }
    }
    if (CheckDinoCollision()) {
      state_ = ScreenState::GameOver;
    }
    if (elapsedSeconds >= 0.5f) {
      score++;
      elapsedSeconds = 0;
    }
    break;
  }
}

void DinoGame::StartRound(float groundY) {
  if (!dino_.Reset(groundY)) {
    return;
  }
  obstacles_.clear();

  spawnTimer_ = 0.0f;
  spawnInterval_ = firstSpawnInterval_;
  difficultyLevel_ = 1;
  score = 0;
  elapsedSeconds = 0;
  elapsedSecondsEyesOpen = 0.0f;
  state_ = ScreenState::Playing;
}

void DinoGame::UpdateObstacles(float dt, float screenWidth, float groundY) {
  for (auto &obstacle : obstacles_) {
    obstacle.update(dt);
  }

  std::erase_if(obstacles_,
                [](const Obstacle &obstacle) { return !obstacle.isActive(); });

  spawnTimer_ += dt;
  if (spawnTimer_ >= spawnInterval_) {
    spawnTimer_ -= spawnInterval_;

    auto &obstacle = obstacles_.emplace_back();
    obstacle.Spawn(screenWidth, groundY);

    switch (difficultyLevel_) {
    case 1:
      spawnInterval_ = RandFloat(0.9f, 1.6f);
      break;
    case 2:
      spawnInterval_ = RandFloat(0.8f, 1.4f);
      break;

    case 3:
      spawnInterval_ = RandFloat(0.6f, 1.1f);
      break;

    default:
      spawnInterval_ = RandFloat(0.9f, 1.6f);
      break;
    }
  }
}

bool DinoGame::CheckDinoCollision() {
  const playground::ColliderData dinocollider{dino_.getBounds(),
                                              dino_.GetAlphaMask()};
  for (const auto &obstacle : obstacles_) {
    const playground::ColliderData obstacleCollider{obstacle.getBounds(),
                                                    obstacle.GetAlphaMask()};
    if (playground::CheckCollision(dinocollider, obstacleCollider)) {
      return true;
    }
  }
  return false;
}

void DinoGame::AdjustDifficulty(int delta) {
  difficultyLevel_ = std::clamp(difficultyLevel_ + delta, 1, 3);
}

void DinoGame::SetDinoSpriteData(playground::Vec2 sourceSize,
                                 const std::vector<std::uint8_t> &mask) {
  const playground::Vec2 worldSize = sourceSize;
  dino_.SetSpriteData(worldSize, mask);
}
