#include "dino_game.h"
#include "../../helpers/helper.h"
#include <algorithm>
#include <iostream>
#include <string>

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
  dino_.Reset(groundY);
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

bool DinoGame::CheckCollision() {
  const Vector2 playerPosition = dino_.getPosition();
  const Vector2 playerSize = dino_.getSize();
  const Rectangle playerBounds{playerPosition.x, playerPosition.y, playerSize.x,
                               playerSize.y};

  for (auto &obstacle : obstacles_) {
    const Vector2 position = obstacle.getPosition();
    const Vector2 size = obstacle.getSize();
    const Rectangle obstacleBounds{position.x, position.y, size.x, size.y};

    if (CheckCollisionRecs(playerBounds, obstacleBounds)) {
      return true;
    }
  }

  return false;
}

bool DinoGame::CheckDinoCollision() {
  const Vector2 playerPosition = dino_.getPosition();
  const Vector2 playerSize = dino_.getSize();
  const std::vector<std::uint8_t> &aMask = dino_.GetAlphaMask();
  const Rectangle spriteBounds{playerPosition.x, playerPosition.y, playerSize.x,
                               playerSize.y};
  Rectangle collidedRec{};
  for (auto &obstacle : obstacles_) {
    const Vector2 position = obstacle.getPosition();
    const Vector2 size = obstacle.getSize();
    const Rectangle obstacleBounds{position.x, position.y, size.x, size.y};
    if (CheckCollisionRecs(spriteBounds, obstacleBounds)) {

      collidedRec = GetCollisionRec(spriteBounds, obstacleBounds);

      for (size_t i = 0; i < aMask.size(); i++) {
        if (aMask[i] != 0) {
          Vector2 realWorld{
              playerPosition.x + (i % static_cast<int>(playerSize.x)),
              playerPosition.y + (i / static_cast<int>(playerSize.y))};
          if (CheckCollisionPointRec(realWorld, collidedRec)) {
            std::cout << "collided" << realWorld.x << " , " << realWorld.y
                      << std::endl;
            return true;
          }
        }
      }
    }
  }
  return false;
}

void DinoGame::AdjustDifficulty(int delta) {
  difficultyLevel_ = std::clamp(difficultyLevel_ + delta, 1, 3);
}

void DinoGame::LoadAssets() { dino_.LoadDinoTexture(); }
void DinoGame::UnloadAssets() { dino_.UnloadDinoTexture(); }

void DinoGame::Draw(float screenWidth, float groundY, float screenHeight) {
  std::string str = "Difficulty = " + std::to_string(difficultyLevel_);
  const char *cstr = str.c_str();
  std::string str_score = "Score = " + std::to_string(score);
  const char *cstr_score = str_score.c_str();
  switch (state_) {
  case ScreenState::Menu:
    DrawText("Press Enter to start", 40, 40, 32, BLACK);
    break;

  case ScreenState::Playing:
    drawWorld(screenWidth, groundY);
    drawHud();
    break;

  case ScreenState::GameOver:
    drawWorld(screenWidth, groundY);
    drawHud();
    drawGameOverOverlay(screenWidth, screenHeight);
    break;
  }
}

void DinoGame::drawMenu() const {
  DrawText("Press Enter to start", 40, 40, 32, BLACK);
}

void DinoGame::drawWorld(float screenWidth, float groundY) {
  DrawLineEx({0.0f, groundY}, {screenWidth, groundY}, 5.0f, BLACK);
  dino_.render();
  for (auto &obstacle : obstacles_) {
    obstacle.render();
  }
}

void DinoGame::drawHud() const {
  std::string str = "Difficulty = " + std::to_string(difficultyLevel_);
  const char *cstr = str.c_str();
  std::string str_score = "Score = " + std::to_string(score);
  const char *cstr_score = str_score.c_str();
  DrawText(cstr, 50, 50, 24, BLACK);
  DrawText(cstr_score, 50, 82, 24, BLACK);
}

void DinoGame::drawGameOverOverlay(float screenWidth,
                                   float screenHeight) const {

  int titleFontSize = 48;
  int titleWidth = MeasureText("Game Over", titleFontSize);
  DrawText("Game Over", (screenWidth - titleWidth) / 2, screenHeight / 2 - 50,
           titleFontSize, BLACK);

  int subFontSize = 24;
  int subWidth = MeasureText("Press Enter to restart", subFontSize);
  DrawText("Press Enter to restart", (screenWidth - subWidth) / 2,
           screenHeight / 2 + 10, subFontSize, BLACK);
}