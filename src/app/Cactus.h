#pragma once
#include "Obstacle.h"

class Cactus : public Obstacle {
private:
  /* data */
public:
  explicit Cactus(/* args */);
  ~Cactus() override;
  void render() override;
  void update(float dt) override;
};
