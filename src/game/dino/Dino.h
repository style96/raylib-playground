#pragma once
#include "../../helpers/collider.h"
#include <raylib.h>
#include <vector>

class Dino {
private:
  Rectangle player{0, 0, 0, 0};
  Color color = BLACK;
  float velocityY = 0.0f;
  float gravity = 1800.0f;
  float jumpSpeed = 650.0f;
  Texture2D texture{0};
  float scale = 0.0f;
  std::vector<std::uint8_t> alphaMask;
  s_PackedAlphaMask packedMask_{};

public:
  Dino() = default;
  ~Dino();
  Dino(const Dino &) = delete;
  Dino &operator=(const Dino &) = delete;
  void Reset(float groundY);
  void render();
  void update(float dt, bool jumpPressed, float groundY, bool downPressed);
  Vector2 getPosition();
  Vector2 getSize();
  void LoadDinoTexture();
  void UnloadDinoTexture();
  const std::vector<std::uint8_t> &GetAlphaMask() const;
  const s_PackedAlphaMask &GetPackedAlphaMask() const;
};
