#pragma once
#include "../../core/math_types.h"
#include <cstdint>
#include <vector>

class Dino {
private:
  playground::Rect player{0, 0, 0, 0};
  float velocityY = 0.0f;
  float gravity = 1800.0f;
  float jumpSpeed = 650.0f;
  std::vector<std::uint8_t> alphaMask;
  playground::Vec2 worldSize_{};

public:
  Dino() = default;
  Dino(const Dino &) = delete;
  Dino &operator=(const Dino &) = delete;
  bool Reset(float groundY);
  void update(float dt, bool jumpPressed, float groundY, bool downPressed);
  const playground::Rect getBounds() const;
  const std::vector<std::uint8_t> &GetAlphaMask() const;
  void SetSpriteData(playground::Vec2 worldSize,
                     const std::vector<std::uint8_t> &mask);
};
