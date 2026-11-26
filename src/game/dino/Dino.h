#pragma once
#include <raylib.h>

class Dino {
private:
  Rectangle player{0, 0, 0, 0};
  Color color = BLACK;
  float velocityY = 0.0f;
  float gravity = 1800.0f;
  float jumpSpeed = 650.0f;

public:
  Dino() = default;
  ~Dino() = default;
  void Reset(float groundY);
  void render();
  void update(float dt, bool jumpPressed, float groundY, bool downPressed);
  Vector2 getPosition();
  Vector2 getSize();
};
