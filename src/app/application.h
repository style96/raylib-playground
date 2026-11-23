#pragma once
#include "../game/dino/dino_game.h"
#include "../input/blink_source.h"
#include "app_config.h"
#include "raylib.h"
#include <memory>
#include <vector>

class Application {
private:
  BlinkSource &blinkSource_;
  DinoGame game_;

public:
  explicit Application(BlinkSource &blinkSource);
  void Run();
};
