#pragma once

#include "game_link.h"

namespace game_link {

class DinoHost {
public:
  DinoHost();
  void Receive(char byte);
  void Tick();
  DinoScene Scene() const { return CaptureScene(game_); }

  static constexpr int ticksPerSecond = 60;

private:
  DinoGame game_;
  LineReader reader_;
  unsigned actions_ = 0;
};

} // namespace game_link
