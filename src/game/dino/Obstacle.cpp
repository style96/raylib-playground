#include "Obstacle.h"
#include "../../helpers/helper.h"
#include <cmath>

void Obstacle::Spawn(float x, float groundY) {
  const float width =
      std::round(RandFloat(config_.minObstacleWidth, config_.maxObstacleWidth));
  const float height = std::round(
      RandFloat(config_.minObstacleHeight, config_.maxObstacleHeight));

  rect = playground::Rect{x, groundY - height, width, height};
  const auto maskWidth = static_cast<std::size_t>(width);
  const auto maskHeight = static_cast<std::size_t>(height);
  alphaMask_.assign(maskWidth * maskHeight, std::uint8_t{1});
  active = true;
}

Obstacle::Obstacle(GameConfig config) { config_ = config; }

Obstacle::~Obstacle() {}

void Obstacle::update(float dt) {
  rect.x -= config_.obstacleSpeed * dt;

  if (rect.x + rect.width < 0.0f) {
    active = false;
  }
}

bool Obstacle::isActive() const { return active; }

playground::Rect Obstacle::getBounds() const { return rect; }

const std::vector<std::uint8_t> &Obstacle::GetAlphaMask() const {
  return alphaMask_;
}
