#include "dino_renderer.h"
#include "dino_assets.h"
#include <algorithm>
#include <cmath>
#include <raylib.h>
#include <string>

namespace {
constexpr float groundLineThickness = 5.0f;
constexpr int menuInset = 40;
constexpr int menuFontSize = 32;
constexpr int hudInset = 50;
constexpr int hudFontSize = 24;
constexpr int hudRowGap = 8;
constexpr int gameOverTitleFontSize = 48;
constexpr int gameOverPromptFontSize = 24;
constexpr int gameOverRowGap = 12;
constexpr float minHudOutputFontSize = 16.0f;
constexpr float maxUiFontScale = 3.0f;
} // namespace

void DinoRenderer::drawDino(playground::Rect bounds) const {
  const Texture2D &texture = assets_.GetTexture();

  const Rectangle source{
      0.0f,
      0.0f,
      static_cast<float>(texture.width),
      static_cast<float>(texture.height),
  };

  const Rectangle destination{
      bounds.x,
      bounds.y,
      bounds.width,
      bounds.height,
  };
  DrawTexturePro(texture, source, destination, Vector2{}, 0.0f, WHITE);
}

DinoRenderer::DinoRenderer(const DinoAssets &assets) : assets_(assets) {}

void DinoRenderer::Draw(float screenWidth, float groundY, float screenHeight,
                        float viewportScale, const DinoGame &game) {
  const float outputFontSize = hudFontSize * viewportScale;
  const float fontScale =
      std::max(1.0f, minHudOutputFontSize /
                         std::max(outputFontSize,
                                  minHudOutputFontSize / maxUiFontScale));

  switch (game.GetScreenState()) {
  case ScreenState::Menu:
    drawMenu(fontScale);
    break;

  case ScreenState::Playing:
    drawWorld(screenWidth, groundY, game.GetDinoBounds(), game.GetObstacles());
    drawHud(game.GetDifficultyLevel(), game.GetScore(), fontScale);
    break;

  case ScreenState::GameOver:
    drawWorld(screenWidth, groundY, game.GetDinoBounds(), game.GetObstacles());
    drawHud(game.GetDifficultyLevel(), game.GetScore(), fontScale);
    drawGameOverOverlay(screenWidth, screenHeight, fontScale);
    break;
  }
}

void DinoRenderer::drawMenu(float fontScale) const {
  const int fontSize = static_cast<int>(std::ceil(menuFontSize * fontScale));
  DrawText("Press Enter to start", menuInset, menuInset, fontSize, BLACK);
}

void DinoRenderer::drawWorld(float screenWidth, float groundY,
                             const playground::Rect dinoBounds,
                             const std::vector<Obstacle> &obstacles) {
  DrawLineEx({0.0f, groundY}, {screenWidth, groundY}, groundLineThickness,
             BLACK);
  drawDino(dinoBounds);

  for (const auto &obstacle : obstacles) {
    const auto bounds = obstacle.getBounds();
    DrawRectangleRec(Rectangle{bounds.x, bounds.y, bounds.width, bounds.height},
                     BLACK);
  }
}

void DinoRenderer::drawHud(int difficultyLevel, int score,
                           float fontScale) const {
  const int fontSize = static_cast<int>(std::ceil(hudFontSize * fontScale));
  const std::string difficultyText =
      "Difficulty = " + std::to_string(difficultyLevel);
  const std::string scoreText = "Score = " + std::to_string(score);
  DrawText(difficultyText.c_str(), hudInset, hudInset, fontSize, BLACK);
  DrawText(scoreText.c_str(), hudInset, hudInset + fontSize + hudRowGap,
           fontSize, BLACK);
}

void DinoRenderer::drawGameOverOverlay(float screenWidth, float screenHeight,
                                       float fontScale) const {
  constexpr char title[] = "Game Over";
  constexpr char prompt[] = "Press Enter to restart";
  const int titleSize =
      static_cast<int>(std::ceil(gameOverTitleFontSize * fontScale));
  const int promptSize =
      static_cast<int>(std::ceil(gameOverPromptFontSize * fontScale));
  const int blockHeight = titleSize + gameOverRowGap + promptSize;
  const int titleY = static_cast<int>((screenHeight - blockHeight) / 2);
  const int titleX =
      static_cast<int>((screenWidth - MeasureText(title, titleSize)) / 2);
  const int promptX =
      static_cast<int>((screenWidth - MeasureText(prompt, promptSize)) / 2);

  DrawText(title, titleX, titleY, titleSize, BLACK);
  DrawText(prompt, promptX, titleY + titleSize + gameOverRowGap, promptSize,
           BLACK);
}
