#include "Dino.h"

void Dino::render() { DrawRectangleRec(player, color); }

void Dino::update(float dt) {
  const float groundY = GetScreenHeight() * 0.7f;
  player = Rectangle{100, groundY - 150.0f, 120.0f, 150.0f};
}

Vector2 Dino::getPosition() { return Vector2{player.x, player.y}; }

Vector2 Dino::getSize() { return Vector2{player.width, player.height}; }
