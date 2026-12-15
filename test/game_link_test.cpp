#include "../src/platform/link/dino_host.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace {
void Check(bool condition, const char *description) {
  if (!condition) {
    std::cerr << description << '\n';
    std::exit(EXIT_FAILURE);
  }
}

void Send(game_link::DinoHost &host, const std::string &bytes) {
  for (const char byte : bytes) {
    host.Receive(byte);
  }
}

DinoScene ReceiveScene(const game_link::DinoHost &host) {
  game_link::LineReader reader;
  DinoScene scene;
  bool received = false;
  for (const char byte : game_link::EncodeScene(host.Scene())) {
    if (reader.Push(byte)) {
      received = game_link::DecodeScene(reader.Line(), scene);
    }
  }
  Check(received, "The desktop must decode an ESP32 snapshot");
  return scene;
}
} // namespace

int main() {
  using namespace game_link;
  DinoHost host;
  Check(ReceiveScene(host).state == ScreenState::Menu, "Starts in the menu");

  Send(host, std::string(1100, 'x') + "I1 1\nI9 1\nI1 16\nI1 1 extra\n");
  host.Tick();
  Check(host.Scene().state == ScreenState::Menu, "Ignores invalid input");

  Send(host, "I1 ");
  host.Tick();
  Check(host.Scene().state == ScreenState::Menu, "Waits for the entire input");
  Send(host, "1\n");
  host.Tick();
  const DinoScene started = ReceiveScene(host);
  Check(started.state == ScreenState::Playing, "Enter starts the ESP32 game");
  Check(started.dino.width == 44 && started.dino.height == 47,
        "Snapshot includes the sprite dimensions");

  Send(host, EncodeInput(Jump) + EncodeInput(Blink));
  host.Tick();
  const DinoScene jumped = ReceiveScene(host);
  Check(jumped.dino.y < started.dino.y, "Jump changes the ESP32 position");
  Check(jumped.difficulty == started.difficulty + 1,
        "A second input before the tick is also applied");

  for (int i = 0; i < 125; ++i) {
    host.Tick();
  }
  const DinoScene later = ReceiveScene(host);
  Check(std::abs(later.dino.y - started.dino.y) < 0.1f,
        "Jump is consumed once and does not stick");
  Check(later.obstacles.size() == 1 && later.score > 0,
        "Snapshot carries obstacles and score");

  DinoScene lastGoodScene = later;
  Check(!DecodeScene("S1 1 1 0 17 100 0 44 47", lastGoodScene),
        "Oversized obstacle count is rejected");
  Check(!DecodeScene("S1 1 1 0 1 100 0 44 47", lastGoodScene),
        "Truncated snapshots are rejected");
  Check(lastGoodScene.score == later.score &&
            lastGoodScene.obstacles.size() == later.obstacles.size(),
        "Invalid snapshots preserve the last good scene");
}
