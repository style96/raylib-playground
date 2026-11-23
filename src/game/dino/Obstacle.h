#pragma once
#include <raylib.h>

class Obstacle {
protected:
  Rectangle rect{0.0f, 0.0f, 50.0f, 50.0f};
  bool active = false;
  float speed = 500.0f;

public:
  virtual ~Obstacle();
  virtual void update(float dt);
  void Spawn(float x, float groundY);
  virtual void render();
  bool isActive() const;
  Vector2 getPosition();
  Vector2 getSize();
};