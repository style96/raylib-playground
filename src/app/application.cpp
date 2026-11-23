#include "application.h"
#include "../rendering/blink_animation.h"
#include "../rendering/blink_overlay.h"

using namespace windowConfig;
Application::Application(BlinkSource &blinkSource)
    : blinkSource_(blinkSource) {}

void Application::Run() {
  InitWindow(windowConfig::width, windowConfig::height, windowConfig::title);
  SetTargetFPS(windowConfig::targetFPS);
  BlinkAnimation blinkAnimation;
  while (!WindowShouldClose()) {
    const float dt = GetFrameTime();
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float groundY = GetScreenHeight() * 0.7f;

    const bool enterPressed = IsKeyPressed(KEY_ENTER);
    const bool jumpPressed = IsKeyPressed(KEY_UP);
    const bool manualBlink = IsKeyPressed(KEY_SPACE);
    const bool sourceBlink = blinkSource_.Poll(dt);
    const bool blinkDetected = sourceBlink || manualBlink;
    game_.Update(dt, enterPressed, jumpPressed, screenWidth, groundY,
                 blinkDetected);
    blinkAnimation.Update(dt, blinkDetected);

    BeginDrawing();
    ClearBackground(RAYWHITE);

    game_.Draw(screenWidth, groundY);
    DrawBlinkOverlay(blinkAnimation.Closure());
    EndDrawing();
  }
  CloseWindow();
}