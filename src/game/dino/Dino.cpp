#include "Dino.h"
#include <iostream>

void Dino::LoadDinoTexture() {
  if (texture.id == 0) {
    Image image = LoadImage("assets/images/dino0.png");

    if (image.data != NULL) {
      alphaMask.resize(image.height * image.width);
      scale = 1;

      texture = LoadTextureFromImage(image);
      for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
          Color pixel = GetImageColor(image, x, y);
          alphaMask[y * image.width + x] = pixel.a > 0;
        }
      }
      packedMask_ = CreatePackedAlphaMask(alphaMask, image.width, image.height);

      UnloadImage(image);
    }
  }
}
void Dino::UnloadDinoTexture() {
  if (texture.id != 0) {
    UnloadTexture(texture);
  }
}

const std::vector<std::uint8_t> &Dino::GetAlphaMask() const {
  return alphaMask;
}

const s_PackedAlphaMask &Dino::GetPackedAlphaMask() const {
  return packedMask_;
}
void Dino::render() {
  DrawTextureEx(texture, getPosition(), 0.0f, 1.0f, WHITE);
}

void Dino::Reset(float groundY) {
  const float width = texture.width * scale;
  const float height = texture.height * scale;
  player = Rectangle{100.0f, groundY - height, width, height};
  velocityY = 0.0f;
}
void Dino::update(float dt, bool jumpPressed, float groundY, bool downPressed) {
  const float standingY = groundY - player.height;
  const bool grounded = player.y >= standingY;
  if (grounded && jumpPressed) {
    velocityY = -jumpSpeed;
  }
  if (downPressed) {
    gravity = 20000.0f;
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

Dino::~Dino() {
  if (texture.id != 0) {
    UnloadTexture(texture);
  }
}