#include "dino_renderer.h"
#include "../../game/dino/Obstacle.h"
#include "dino_assets.h"
#include <raylib.h>
#include <string>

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

const void DinoRenderer::Draw(float screenWidth, float groundY,
                              float screenHeight, const DinoGame &dinogame) {

  switch (dinogame.GetScreenState()) {
  case ScreenState::Menu:
    drawMenu();
    break;

  case ScreenState::Playing:
    drawWorld(screenWidth, groundY, dinogame.GetDinoBounds(),
              dinogame.GetObstacles());
    drawHud(dinogame.GetDifficultyLevel(), dinogame.GetScore());
    break;

  case ScreenState::GameOver:
    drawWorld(screenWidth, groundY, dinogame.GetDinoBounds(),
              dinogame.GetObstacles());
    drawHud(dinogame.GetDifficultyLevel(), dinogame.GetScore());
    drawGameOverOverlay(screenWidth, screenHeight);
    break;
  }
}

void DinoRenderer::drawMenu() const {
  DrawText("Press Enter to start", 40, 40, 32, BLACK);
}

void DinoRenderer::drawWorld(float screenWidth, float groundY,
                             const playground::Rect dinoBounds,
                             const std::vector<Obstacle> &obstacles) {
  DrawLineEx({0.0f, groundY}, {screenWidth, groundY}, 5.0f, BLACK);
  drawDino(dinoBounds);

  for (const auto &obstacle : obstacles) {
    const auto bounds = obstacle.getBounds();
    DrawRectangleRec(Rectangle{bounds.x, bounds.y, bounds.width, bounds.height},
                     BLACK);
  }
}

void DinoRenderer::drawHud(const int difficultyLevel, const int score) const {
  std::string str = "Difficulty = " + std::to_string(difficultyLevel);
  const char *cstr = str.c_str();
  std::string str_score = "Score = " + std::to_string(score);
  const char *cstr_score = str_score.c_str();
  DrawText(cstr, 50, 50, 24, BLACK);
  DrawText(cstr_score, 50, 82, 24, BLACK);
}

void DinoRenderer::drawGameOverOverlay(float screenWidth,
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