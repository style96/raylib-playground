#include "application.h"
#include "../input/smartspectra_source.h"
#include "../rendering/blink_animation.h"
#include "../rendering/blink_overlay.h"
#include <algorithm>

using namespace windowConfig;
void Application::LoadAssets() { game_.LoadAssets(); }
void Application::UnloadAssets() { game_.UnloadAssets(); }
Application::Application(BlinkSource &blinkSource)
    : blinkSource_(blinkSource) {}

void Application::Run(SmartSpectraSource *cameraSource) {
  InitWindow(windowConfig::width, windowConfig::height, windowConfig::title);
  LoadAssets();
  SetTargetFPS(windowConfig::targetFPS);
  BlinkAnimation blinkAnimation;
  SmartSpectraSource::PreviewFrame previewFrame;
  Texture2D previewTexture{};
  while (!WindowShouldClose()) {
    const float dt = GetFrameTime();
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float screenHeight = static_cast<float>(GetScreenHeight());
    const float groundY = screenHeight * 0.7f;

    const bool enterPressed = IsKeyPressed(KEY_ENTER);
    const bool jumpPressed = IsKeyPressed(KEY_UP);
    const bool downPressed = IsKeyPressed(KEY_DOWN);
    const bool manualBlink = IsKeyPressed(KEY_SPACE);
    const bool sourceBlink = blinkSource_.Poll(dt);
    const bool blinkDetected = sourceBlink || manualBlink;
    game_.Update(dt, enterPressed, jumpPressed, screenWidth, groundY,
                 blinkDetected, downPressed);
    blinkAnimation.Update(dt, blinkDetected);

    if (cameraSource && cameraSource->TakePreviewFrame(previewFrame)) {
      if (previewTexture.id != 0 &&
          previewTexture.width == previewFrame.width &&
          previewTexture.height == previewFrame.height) {
        UpdateTexture(previewTexture, previewFrame.rgb.data());
      } else {
        if (previewTexture.id != 0) {
          UnloadTexture(previewTexture);
        }
        const Image image{previewFrame.rgb.data(), previewFrame.width,
                          previewFrame.height, 1,
                          PIXELFORMAT_UNCOMPRESSED_R8G8B8};
        previewTexture = LoadTextureFromImage(image);
        if (previewTexture.id != 0) {
          SetTextureFilter(previewTexture, TEXTURE_FILTER_BILINEAR);
        }
      }
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);

    game_.Draw(screenWidth, groundY, screenHeight);
    if (previewTexture.id != 0) {
      constexpr float margin = 16.0f;
      const float width = static_cast<float>(previewTexture.width);
      const float height = static_cast<float>(previewTexture.height);
      const float scale = std::min(240.0f / width, 180.0f / height);
      DrawTexturePro(previewTexture, {0.0f, 0.0f, width, height},
                     {screenWidth - margin - width * scale, margin,
                      width * scale, height * scale},
                     {}, 0.0f, WHITE);
    }
    DrawBlinkOverlay(blinkAnimation.Closure());
    EndDrawing();
  }
  if (previewTexture.id != 0) {
    UnloadTexture(previewTexture);
  }
  UnloadAssets();
  CloseWindow();
}
