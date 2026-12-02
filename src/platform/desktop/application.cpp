#include "application.h"

#ifdef PLAYGROUND_HAS_SMARTSPECTRA
#include "../../input/smartspectra_source.h"
#endif

#include "../../rendering/blink_animation.h"
#include "../../rendering/blink_overlay.h"
#include "app_config.h"
#include "dino_assets.h"

#include "dino_renderer.h"
#include <algorithm>
#include <filesystem>
#include <raylib.h>

Application::Application(BlinkSource &blinkSource)
    : blinkSource_(blinkSource) {}

bool Application::Run(SmartSpectraSource *cameraSource) {
  InitWindow(windowConfig::width, windowConfig::height, windowConfig::title);
  const auto dinoAssetPath = (std::filesystem::path{GetApplicationDirectory()} /
                              "assets" / "images" / "dino0.png")
                                 .string();
  bool assetsLoaded = false;
  {
    DinoAssets dino_asset;
    assetsLoaded = dino_asset.Load(dinoAssetPath.c_str());

    if (assetsLoaded) {
      game_.SetDinoSpriteData(dino_asset.GetSpriteSize(),
                              dino_asset.GetAlphaMask());

      DinoRenderer dinoRenderer{dino_asset};
      BlinkAnimation blinkAnimation;
#ifdef PLAYGROUND_HAS_SMARTSPECTRA
      SmartSpectraSource::PreviewFrame previewFrame;
      Texture2D previewTexture{};
#endif

      SetTargetFPS(windowConfig::targetFPS);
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
#ifdef PLAYGROUND_HAS_SMARTSPECTRA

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
#endif
        BeginDrawing();
        ClearBackground(RAYWHITE);
        dinoRenderer.Draw(screenWidth, groundY, screenHeight, game_);
#ifdef PLAYGROUND_HAS_SMARTSPECTRA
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
#endif
        DrawBlinkOverlay(blinkAnimation.Closure());
        EndDrawing();
      }
#ifdef PLAYGROUND_HAS_SMARTSPECTRA

      if (previewTexture.id != 0) {
        UnloadTexture(previewTexture);
      }
#endif
    } else {
      TraceLog(LOG_ERROR,
               "Failed to load required Dino asset: %s (working directory: %s)",
               dinoAssetPath.c_str(), GetWorkingDirectory());
    }
  } // DinoAssets destructor'ı grafik bağlamı açıkken çalışır.
  CloseWindow();
  return assetsLoaded;
}
