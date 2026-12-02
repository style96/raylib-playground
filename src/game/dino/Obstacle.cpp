#include "Obstacle.h"
#include "../../helpers/helper.h"
#include <cmath>

void Obstacle::Spawn(float x, float groundY) {
  const float width = std::round(RandFloat(18.0f, 34.0f));
  const float height = std::round(RandFloat(30.0f, 60.0f));

  rect = playground::Rect{x, groundY - height, width, height};
  const auto maskWidth = static_cast<std::size_t>(width);
  const auto maskHeight = static_cast<std::size_t>(height);
  alphaMask_.assign(maskWidth * maskHeight, std::uint8_t{1});
  active = true;
}

Obstacle::~Obstacle() {}

void Obstacle::update(float dt) {
  rect.x -= speed * dt;

  if (rect.x + rect.width < 0.0f) {
    active = false;
  }
}

bool Obstacle::isActive() const { return active; }

playground::Rect Obstacle::getBounds() const { return rect; }

const std::vector<std::uint8_t> &Obstacle::GetAlphaMask() const {
  return alphaMask_;
}
