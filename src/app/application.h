#pragma once
#include "../game/dino/dino_game.h"
#include "../input/blink_source.h"
#include "app_config.h"

class SmartSpectraSource;

class Application {
private:
  BlinkSource &blinkSource_;
  DinoGame game_;
  void LoadAssets();
  void UnloadAssets();

public:
  explicit Application(BlinkSource &blinkSource);
  void Run(SmartSpectraSource *cameraSource = nullptr);
};
