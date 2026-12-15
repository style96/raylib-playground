#include "serial_port.h"
#include "../../spectator/frame_protocol.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <raylib.h>

namespace {
constexpr const char *spriteFiles[] = {
    "dino0.png", "dino1.png", "dino2.png", "dino0.png", "dead.png"};
using Sprites = std::array<Texture2D, std::size(spriteFiles)>;

struct Viewport {
  Rectangle bounds;
  float scale;

  Rectangle Map(playground::Rect rect) const {
    return {bounds.x + rect.x * scale, bounds.y + rect.y * scale,
            rect.width * scale, rect.height * scale};
  }
};

Viewport FitScene(const DinoFrame &frame) {
  constexpr float margin = 24.0f;
  constexpr float top = 72.0f;
  const float availableWidth = GetScreenWidth() - 2 * margin;
  const float availableHeight = GetScreenHeight() - top - margin;
  const float scale = std::min(availableWidth / frame.width,
                               availableHeight / frame.height);
  const float width = frame.width * scale;
  const float height = frame.height * scale;
  return {{margin + (availableWidth - width) / 2,
           top + (availableHeight - height) / 2, width, height},
          scale};
}

void DrawCentered(const char *text, int y, int fontSize, Color color) {
  DrawText(text, (GetScreenWidth() - MeasureText(text, fontSize)) / 2,
           y, fontSize, color);
}

void DrawWorld(const DinoFrame &frame, const Sprites &sprites) {
  const Viewport view = FitScene(frame);
  const Rectangle area = view.bounds;
  DrawRectangleRec(area, RAYWHITE);
  BeginScissorMode(static_cast<int>(area.x), static_cast<int>(area.y),
                   static_cast<int>(area.width), static_cast<int>(area.height));
  const float ground = std::min(area.y + frame.groundY * view.scale,
                                area.y + area.height - 2);
  DrawLineEx({area.x, ground}, {area.x + area.width, ground}, 2, GRAY);
  const Texture2D sprite = sprites[static_cast<std::size_t>(frame.pose)];
  const Rectangle source{0, 0, static_cast<float>(sprite.width),
                         static_cast<float>(sprite.height)};
  DrawTexturePro(sprite, source, view.Map(frame.dino), {}, 0, WHITE);
  for (int index = 0; index < frame.obstacleCount; ++index) {
    DrawRectangleRec(view.Map(frame.obstacles[index]), DARKGRAY);
  }
  EndScissorMode();
}

void DrawSpectator(const DinoFrame &frame, bool received, const char *status,
                   const Sprites &sprites) {
  ClearBackground(Color{24, 28, 35, 255});
  DrawText(status, 24, 20, 20, LIGHTGRAY);
  if (!received) {
    DrawCentered("Waiting for an ESP32 frame", GetScreenHeight() / 2, 24, WHITE);
    return;
  }

  DrawText(TextFormat("Score %d   Difficulty %d", frame.score, frame.difficulty),
           24, 46, 18, WHITE);
  if (frame.screen != ScreenState::Menu) {
    DrawWorld(frame, sprites);
  }
  if (frame.screen == ScreenState::Menu) {
    DrawCentered("Press the ESP32 button to start", GetScreenHeight() / 2,
                 24, WHITE);
  } else if (frame.screen == ScreenState::GameOver) {
    const int center = GetScreenHeight() / 2;
    DrawCentered("Game over", center, 32, BLACK);
    DrawCentered("Press the ESP32 button to restart", center + 40, 20, DARKGRAY);
  }
}

void WatchPort(const char *device, const Sprites &sprites) {
  SerialPort port;
  spectator::FrameReader reader;
  DinoFrame frame;
  bool received = false;
  double lastFrame = 0;
  double nextOpen = 0;
  std::array<char, 4096> bytes;

  while (!WindowShouldClose()) {
    const double now = GetTime();
    if (!port.IsOpen() && now >= nextOpen) {
      if (port.Open(device)) {
        reader = {};
        lastFrame = -1.0;
      }
      nextOpen = now + 1.0;
    }
    if (port.IsOpen()) {
      const int count = port.Read(bytes);
      if (count < 0) {
        port.Close();
        nextOpen = now + 1.0;
      } else if (reader.Read({bytes.data(), static_cast<std::size_t>(count)},
                             frame)) {
        received = true;
        lastFrame = now;
      }
    }
    const char *status = "Serial port unavailable";
    if (port.IsOpen()) {
      status = received && now - lastFrame < 1.0 ? "Live" : "Waiting for data";
    }
    BeginDrawing();
    DrawSpectator(frame, received, TextFormat("%s  |  %s", status, device),
                  sprites);
    EndDrawing();
  }
}
} // namespace

int main(int argc, char **argv) {
  if (argc != 2) {
    std::fprintf(stderr, "Usage: dino_spectator COM7 (or /dev/ttyUSB0)\n");
    return EXIT_FAILURE;
  }

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(960, 560, "ESP32 Dino Spectator");
  SetWindowMinSize(480, 320);
  SetTargetFPS(60);

  Sprites sprites{};
  const auto imageDir =
      std::filesystem::path(GetApplicationDirectory()) / "assets" / "spectator";
  bool loaded = true;
  for (std::size_t index = 0; index < sprites.size(); ++index) {
    sprites[index] =
        LoadTexture((imageDir / spriteFiles[index]).string().c_str());
    loaded = loaded && sprites[index].id != 0;
  }
  if (loaded) {
    WatchPort(argv[1], sprites);
  }
  for (const auto &sprite : sprites) {
    if (sprite.id != 0) {
      UnloadTexture(sprite);
    }
  }
  CloseWindow();
  return loaded ? EXIT_SUCCESS : EXIT_FAILURE;
}
