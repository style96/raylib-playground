#pragma once
#include "../../core/math_types.h"
#include "../../game/dino/dino_game.h"

class DinoAssets;

class DinoRenderer {
private:
  const DinoAssets &assets_;
  void drawDino(playground::Rect bounds) const;

public:
  explicit DinoRenderer(const DinoAssets &assets);
  const void Draw(float screenWidth, float groundY, float screenHeight,
                  const DinoGame &dinogame);
  void drawMenu() const;
  void drawWorld(float screenWidth, float groundY,
                 const playground::Rect dinoBounds,
                 const std::vector<Obstacle> &obstacles);
  void drawHud(const int difficultyLevel, const int score) const;
  void drawGameOverOverlay(float screenWidth, float screenHeight) const;
};
