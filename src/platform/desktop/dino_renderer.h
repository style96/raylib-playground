#pragma once
#include "../../core/math_types.h"
#include "../../game/dino/Obstacle.h"
#include "../../game/dino/dino_game.h"

class DinoAssets;

class DinoRenderer {
private:
  const DinoAssets &assets_;
  void drawDino(playground::Rect bounds) const;
  void drawMenu(float fontScale) const;
  void drawWorld(float screenWidth, float groundY,
                 const playground::Rect dinoBounds,
                 const std::vector<Obstacle> &obstacles);
  void drawHud(int difficultyLevel, int score, float fontScale) const;
  void drawGameOverOverlay(float screenWidth, float screenHeight,
                           float fontScale) const;

public:
  explicit DinoRenderer(const DinoAssets &assets);
  void Draw(float screenWidth, float groundY, float screenHeight,
            float viewportScale, const DinoGame &game);
};
