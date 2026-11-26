#include "Dino.h"

void Dino::render() { DrawRectangleRec(player, color); }

void Dino::Reset(float groundY) {
  player = Rectangle{100.0f, groundY - 150.0f, 120.0f, 150.0f};
  velocityY = 0.0f;
}
void Dino::update(float dt, bool jumpPressed, float groundY, bool downPressed) {
  const float standingY = groundY - player.height;
  const bool grounded = player.y >= standingY;
  if (grounded && jumpPressed) {
    velocityY = -jumpSpeed;
  }
  if (downPressed) {
    gravity = 30000.0f;
  }
  player.y += velocityY * dt + 0.5f * gravity * dt * dt;
  velocityY += gravity * dt;
  if (player.y >= standingY) {
    player.y = standingY;
    velocityY = 0.0f;
    gravity = 1800.0f;
  }
}

Vector2 Dino::getPosition() { return Vector2{player.x, player.y}; }

Vector2 Dino::getSize() { return Vector2{player.width, player.height}; }
