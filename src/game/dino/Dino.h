#pragma once
#include "../../core/math_types.h"
#include <cstdint>
#include <vector>

namespace playground {
struct ColliderData;
}

class Dino {
private:
  static constexpr float normalGravity = 1800.0f;
  playground::Rect player{0, 0, 0, 0};
  float velocityY = 0.0f;
  float gravity = normalGravity;
  std::vector<std::uint8_t> alphaMask;
  playground::Vec2 maskSize_{};
  playground::Vec2 worldSize_{};

public:
  Dino() = default;
  Dino(const Dino &) = delete;
  Dino &operator=(const Dino &) = delete;
  bool Reset(float startX, float groundY);
  void update(float dt, bool jumpPressed, float groundY, bool downPressed);
  const playground::Rect getBounds() const;
  playground::ColliderData GetCollider() const;
  void SetSpriteData(playground::Vec2 sourceSize,
                     const std::vector<std::uint8_t> &mask, float scale);
};
