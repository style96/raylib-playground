#include "application.h"
#include "../helpers/helper.h"
#include "../rendering/blink_animation.h"
#include "../rendering/blink_overlay.h"
#include <algorithm>
#include <iostream>

using namespace windowConfig;
Application::Application(BlinkSource &blinkSource)
    : blinkSource_(blinkSource), dino(std::make_unique<Dino>()) {}

void Application::Run() {
  InitWindow(windowConfig::width, windowConfig::height, windowConfig::title);
  SetTargetFPS(windowConfig::targetFPS);
  BlinkAnimation blinkAnimation;
  while (!WindowShouldClose()) {
    const float frameSeconds = GetFrameTime();
    const bool sourceBlink = blinkSource_.Poll(frameSeconds);
    const bool manualBlink = IsKeyPressed(KEY_SPACE);
    const bool enterPressed = IsKeyPressed(KEY_ENTER);

    // Update the current state and handle transitions.
    switch (game_state_) {
    case ScreenState::STATE_MENU:
    case ScreenState::STATE_GAME_OVER: {
      if (enterPressed) {
        StartRound();
      }
      break;
    }
    case ScreenState::STATE_PLAYING: {
      const float groundY = GetScreenHeight() * 0.7f;
      const bool jumpPressed = IsKeyPressed(KEY_UP);
      dino->update(frameSeconds, jumpPressed, groundY);
      UpdateObstacles(frameSeconds);
      if (CheckCollision()) {
        game_state_ = ScreenState::STATE_GAME_OVER;
      }
      break;
    }
    }

    blinkAnimation.Update(frameSeconds, sourceBlink || manualBlink);
    BeginDrawing();
    ClearBackground(RAYWHITE);

    switch (game_state_) {
    case ScreenState::STATE_MENU:
      DrawText("Press Enter to start", 40, 40, 32, BLACK);
      break;
    case ScreenState::STATE_PLAYING:
      DrawGroundLine(BLACK);
      DrawPlayer(DARKBROWN);
      DrawObstacles(BLACK); // Your current function draws active obstacles.
      break;
    case ScreenState::STATE_GAME_OVER:
      DrawText("Game Over", 40, 40, 50, BLACK);
      DrawText("Press Enter to restart", 40, 105, 24, BLACK);
      break;
    }
    DrawBlinkOverlay(blinkAnimation.Closure());
    EndDrawing();
  }
  CloseWindow();
}

void Application::StartRound() {
  obstacles.clear();
  obstacles.push_back(std::make_unique<Cactus>());
  const float groundY = GetScreenHeight() * 0.7f;
  dino->Reset(groundY);

  game_state_ = ScreenState::STATE_PLAYING;
}

void Application::DrawGroundLine(Color color) {
  const float groundY = GetScreenHeight() * 0.7f;
  Vector2 groundStart = {0, groundY};
  Vector2 groundEnd = {static_cast<float>(GetScreenWidth()), groundY};
  DrawLineEx(groundStart, groundEnd, 5.0f, color);
}

void Application::DrawPlayer(Color color) { dino->render(); }

void Application::UpdateObstacles(float dt) {
  for (auto &obstacle : obstacles) {
    obstacle->update(dt);
  }
  obstacles.erase(std::remove_if(obstacles.begin(), obstacles.end(),
                                 [](const auto &obstacle) {
                                   return !obstacle->isActive();
                                 }),
                  obstacles.end());
  spawnTimer += dt;
  if (spawnTimer >= spawnInterval) {
    spawnTimer -= spawnInterval;

    auto cactus = std::make_unique<Cactus>();
    const float screenWidth = static_cast<float>(GetScreenWidth());
    cactus->Spawn(screenWidth, GetScreenHeight() * 0.7f);
    obstacles.push_back(std::move(cactus));
    spawnInterval = RandFloat(0.9f, 1.6f);
  }
}

void Application::DrawObstacles(Color color) {
  const float dt = GetFrameTime();
  std::cout << "Application::DrawCollision icinde :" << std::endl;
  // Move obstacles
  for (auto &obstacle : obstacles) {
    std::cout << "Application::DrawCollision for loop obstacle active :"
              << obstacle->isActive() << std::endl;

    if (!obstacle->isActive()) {
      continue;
    }

    obstacle->render();
  }
}

bool Application::CheckCollision() {
  bool ret = false;
  for (auto &obs : obstacles) {
    if (obs->isActive()) {
      ret = CheckCollisionRecs(
          Rectangle{obs->getPosition().x, obs->getPosition().y,
                    obs->getSize().x, obs->getSize().y},
          Rectangle{dino->getPosition().x, dino->getPosition().y,
                    dino->getSize().x, dino->getSize().y});
      if (ret == true)
        return true;
    }
  }
  return ret;
}
