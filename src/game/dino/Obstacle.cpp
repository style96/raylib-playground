#include "Obstacle.h"
#include "../../helpers/helper.h"

Obstacle::~Obstacle() {}

void Obstacle::Spawn(float x, float groundY) {
  const float width = RandFloat(18.0f, 34.0f);
  const float height = RandFloat(30.0f, 60.0f);

  rect = Rectangle{x, groundY - height, width, height};
  active = true;
}

void Obstacle::update(float dt) {
  rect.x -= speed * dt;

  if (rect.x + rect.width < 0.0f) {
    active = false;
  }
}

void Obstacle::render() { DrawRectangleRec(rect, BLACK); }

bool Obstacle::isActive() const { return active; }

Vector2 Obstacle::getPosition() { return Vector2{rect.x, rect.y}; }

Vector2 Obstacle::getSize() { return Vector2{rect.width, rect.height}; }
