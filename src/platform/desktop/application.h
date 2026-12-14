#pragma once
#include "../../game/dino/dino_game.h"
#include "../../game/dino/game_config.h"
#include "../../input/blink_source.h"

class SmartSpectraSource;

class Application {
private:
  BlinkSource &blinkSource_;
  DinoGame game_{GameConfig{}};

public:
  explicit Application(BlinkSource &blinkSource);
  bool Run(SmartSpectraSource *cameraSource = nullptr);
};
