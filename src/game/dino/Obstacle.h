#pragma once
#include "../../core/math_types.h"
#include <cstdint>
#include <vector>

class Obstacle {
private:
  playground::Rect rect{0.0f, 0.0f, 50.0f, 50.0f};
  bool active = false;
  float speed = 500.0f;
  std::vector<std::uint8_t> alphaMask_;

public:
  ~Obstacle();
  void update(float dt);
  void Spawn(float x, float groundY);
  bool isActive() const;
  playground::Rect getBounds() const;
  const std::vector<std::uint8_t> &GetAlphaMask() const;
};