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
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(windowConfig::initialWindowWidth,
             windowConfig::initialWindowHeight, windowConfig::title);
  const RenderTexture2D scene = LoadRenderTexture(windowConfig::logicalWidth,
                                                  windowConfig::logicalHeight);
  if (scene.id == 0) {
    TraceLog(LOG_ERROR, "Failed to create the game render texture");
    CloseWindow();
    return false;
  }
  SetTextureFilter(scene.texture, TEXTURE_FILTER_BILINEAR);

  constexpr float logicalWidth = static_cast<float>(windowConfig::logicalWidth);
  constexpr float logicalHeight =
      static_cast<float>(windowConfig::logicalHeight);
  constexpr float groundHeightRatio = 0.7f;
  constexpr float groundY = logicalHeight * groundHeightRatio;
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

        const bool enterPressed = IsKeyPressed(KEY_ENTER);
        const bool jumpPressed = IsKeyPressed(KEY_UP);
        const bool downPressed = IsKeyPressed(KEY_DOWN);
        const bool manualBlink = IsKeyPressed(KEY_SPACE);
        const bool sourceBlink = blinkSource_.Poll(dt);
        const bool blinkDetected = sourceBlink || manualBlink;
        game_.Update(dt, enterPressed, jumpPressed, logicalWidth, groundY,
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
        const float windowWidth = static_cast<float>(GetScreenWidth());
        const float windowHeight = static_cast<float>(GetScreenHeight());
        const float viewportScale =
            std::min(windowWidth / logicalWidth, windowHeight / logicalHeight);
        BeginTextureMode(scene);
        ClearBackground(RAYWHITE);
        dinoRenderer.Draw(logicalWidth, groundY, logicalHeight, viewportScale,
                          game_);
#ifdef PLAYGROUND_HAS_SMARTSPECTRA
        if (previewTexture.id != 0) {
          constexpr float previewMargin = 16.0f;
          constexpr float previewMaxWidth = 240.0f;
          constexpr float previewMaxHeight = 180.0f;
          const float width = static_cast<float>(previewTexture.width);
          const float height = static_cast<float>(previewTexture.height);
          const float previewScale =
              std::min(previewMaxWidth / width, previewMaxHeight / height);
          DrawTexturePro(previewTexture, {0.0f, 0.0f, width, height},
                         {logicalWidth - previewMargin - width * previewScale,
                          previewMargin, width * previewScale,
                          height * previewScale},
                         {}, 0.0f, WHITE);
        }
#endif
        DrawBlinkOverlay(blinkAnimation.Closure(), windowConfig::logicalWidth,
                         windowConfig::logicalHeight);
        EndTextureMode();

        const float viewportWidth = logicalWidth * viewportScale;
        const float viewportHeight = logicalHeight * viewportScale;
        const Rectangle viewport{
            (windowWidth - viewportWidth) * 0.5f,
            (windowHeight - viewportHeight) * 0.5f,
            viewportWidth,
            viewportHeight,
        };

        BeginDrawing();
        ClearBackground(BLACK);
        // A render texture is vertically flipped when drawn as a texture.
        DrawTexturePro(scene.texture,
                       {0.0f, 0.0f, logicalWidth, -logicalHeight}, viewport, {},
                       0.0f, WHITE);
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
  } // Destroy DinoAssets while the graphics context is still open.
  UnloadRenderTexture(scene);
  CloseWindow();
  return assetsLoaded;
}
