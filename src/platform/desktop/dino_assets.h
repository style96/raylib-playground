#pragma once
#include "../../core/math_types.h"
#include <cstdint>
#include <raylib.h>
#include <vector>

class DinoAssets {
private:
  Texture2D texture{0};
  std::vector<std::uint8_t> alphaMask;
  void UnloadDinoTexture();
  playground::Vec2 spriteSize_{};

public:
  DinoAssets() = default;
  DinoAssets &operator=(const DinoAssets &) = delete;
  DinoAssets(const DinoAssets &) = delete;
  ~DinoAssets();
  bool Load(const char *path);
  const std::vector<std::uint8_t> &GetAlphaMask() const;
  const playground::Vec2 GetSpriteSize();
  const Texture2D &GetTexture() const;
};
