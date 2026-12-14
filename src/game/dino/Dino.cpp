#include "Dino.h"
#include "../../core/collider.h"
#include <iostream>

namespace {
constexpr float jumpSpeed = 650.0f;
constexpr float fastFallGravity = 20000.0f;
} // namespace

playground::ColliderData Dino::GetCollider() const {
  return {player, alphaMask, maskSize_};
}

void Dino::SetSpriteData(playground::Vec2 sourceSize,
                         const std::vector<std::uint8_t> &mask, float scale) {
  maskSize_ = sourceSize;
  worldSize_ = {sourceSize.x * scale, sourceSize.y * scale};
  alphaMask = mask;
}

// const s_PackedAlphaMask &Dino::GetPackedAlphaMask() const {
//   return packedMask_;
// }

bool Dino::Reset(float startX, float groundY) {
  playground::Rect bounds{startX, groundY - worldSize_.y, worldSize_.x,
                          worldSize_.y};
  if (!playground::IsValidCollider({bounds, alphaMask, maskSize_})) {
    return false;
  }
  player = bounds;
  velocityY = 0.0f;
  gravity = normalGravity;
  return true;
}
void Dino::update(float dt, bool jumpPressed, float groundY, bool downPressed) {
  const float standingY = groundY - player.height;
  const bool grounded = player.y >= standingY;
  if (grounded && jumpPressed) {
    velocityY = -jumpSpeed;
  }
  if (downPressed) {
    gravity = fastFallGravity;
  }
  player.y += velocityY * dt + 0.5f * gravity * dt * dt;
  velocityY += gravity * dt;
  if (player.y >= standingY) {
    player.y = standingY;
    velocityY = 0.0f;
    gravity = normalGravity;
  }
}

const playground::Rect Dino::getBounds() const { return player; }
