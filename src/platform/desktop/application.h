#pragma once
#include "../../game/dino/dino_game.h"
#include "../../input/blink_source.h"

class SmartSpectraSource;

class Application {
private:
  BlinkSource &blinkSource_;
  DinoGame game_;

public:
  explicit Application(BlinkSource &blinkSource);
  bool Run(SmartSpectraSource *cameraSource = nullptr,
           const char *serialPort = nullptr);
};
