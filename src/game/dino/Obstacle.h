#pragma once
#include <raylib.h>

class Obstacle {
private:
  Rectangle rect{0.0f, 0.0f, 50.0f, 50.0f};
  bool active = false;
  float speed = 500.0f;

public:
  void update(float dt);
  void Spawn(float x, float groundY);
  void render();
  bool isActive() const;
  Rectangle getBounds() const { return rect; }
  Vector2 getPosition() const;
  Vector2 getSize() const;
};
