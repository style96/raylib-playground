#pragma once
#include "../../core/math_types.h"
#include <cstdint>
#include <vector>

class Obstacle {
private:
  playground::Rect rect{};
  bool active = false;
  std::vector<std::uint8_t> alphaMask_;

public:
  ~Obstacle();
  void update(float dt);
  void Spawn(float x, float groundY);
  bool isActive() const;
  playground::Rect getBounds() const;
  const std::vector<std::uint8_t> &GetAlphaMask() const;
};
