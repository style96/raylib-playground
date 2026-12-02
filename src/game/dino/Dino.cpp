#include "Dino.h"
#include "../../core/collider.h"
#include <iostream>

const std::vector<std::uint8_t> &Dino::GetAlphaMask() const {
  return alphaMask;
}

void Dino::SetSpriteData(playground::Vec2 worldSize,
                         const std::vector<std::uint8_t> &mask) {
  worldSize_ = worldSize;
  alphaMask = mask;
}

// const s_PackedAlphaMask &Dino::GetPackedAlphaMask() const {
//   return packedMask_;
// }

bool Dino::Reset(float groundY) {
  playground::Rect bounds{100.0f, groundY - worldSize_.y, worldSize_.x,
                          worldSize_.y};
  if (!playground::IsValidCollider({bounds, alphaMask})) {
    return false;
  }
  player = bounds;
  velocityY = 0.0f;
  return true;
}
void Dino::update(float dt, bool jumpPressed, float groundY, bool downPressed) {
  const float standingY = groundY - player.height;
  const bool grounded = player.y >= standingY;
  if (grounded && jumpPressed) {
    velocityY = -jumpSpeed;
  }
  if (downPressed) {
    gravity = 20000.0f;
  }
  player.y += velocityY * dt + 0.5f * gravity * dt * dt;
  velocityY += gravity * dt;
  if (player.y >= standingY) {
    player.y = standingY;
    velocityY = 0.0f;
    gravity = 1800.0f;
  }
}

const playground::Rect Dino::getBounds() const { return player; }