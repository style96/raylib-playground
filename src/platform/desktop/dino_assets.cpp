#include "dino_assets.h"

const std::vector<std::uint8_t> &DinoAssets::GetAlphaMask() const {
  return alphaMask;
}

const playground::Vec2 DinoAssets::GetSpriteSize() { return spriteSize_; }

bool DinoAssets::Load(const char *path) {
  bool ret = false;
  if (texture.id != 0) {
    return true;
  }
  Image image = LoadImage(path);

  if (image.data != NULL) {
    spriteSize_.x = image.width;
    spriteSize_.y = image.height;
    alphaMask.resize(image.height * image.width);

    texture = LoadTextureFromImage(image);
    if (texture.id == 0) {
      UnloadImage(image);
      return false;
    }
    for (int y = 0; y < image.height; y++) {
      for (int x = 0; x < image.width; x++) {
        Color pixel = GetImageColor(image, x, y);
        alphaMask[y * image.width + x] = pixel.a > 0;
      }
    }
    //      packedMask_ = CreatePackedAlphaMask(alphaMask, image.width,
    //      image.height);

    UnloadImage(image);
    ret = true;
  }
  return ret;
}

const Texture2D &DinoAssets::GetTexture() const { return texture; }

void DinoAssets::UnloadDinoTexture() {
  if (texture.id != 0) {
    UnloadTexture(texture);
    texture = {};
  }
}
DinoAssets::~DinoAssets() {
  if (texture.id != 0) {
    UnloadDinoTexture();
  }
}