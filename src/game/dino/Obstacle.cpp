#include "Obstacle.h"
#include "../../helpers/helper.h"
#include <cmath>

namespace {
constexpr float minObstacleWidth = 18.0f;
constexpr float maxObstacleWidth = 34.0f;
constexpr float minObstacleHeight = 30.0f;
constexpr float maxObstacleHeight = 60.0f;
constexpr float obstacleSpeed = 500.0f;
} // namespace

void Obstacle::Spawn(float x, float groundY) {
  const float width = std::round(RandFloat(minObstacleWidth, maxObstacleWidth));
  const float height = std::round(RandFloat(minObstacleHeight, maxObstacleHeight));

  rect = playground::Rect{x, groundY - height, width, height};
  const auto maskWidth = static_cast<std::size_t>(width);
  const auto maskHeight = static_cast<std::size_t>(height);
  alphaMask_.assign(maskWidth * maskHeight, std::uint8_t{1});
  active = true;
}

Obstacle::~Obstacle() {}

void Obstacle::update(float dt) {
  rect.x -= obstacleSpeed * dt;

  if (rect.x + rect.width < 0.0f) {
    active = false;
  }
}

bool Obstacle::isActive() const { return active; }

playground::Rect Obstacle::getBounds() const { return rect; }

const std::vector<std::uint8_t> &Obstacle::GetAlphaMask() const {
  return alphaMask_;
}
