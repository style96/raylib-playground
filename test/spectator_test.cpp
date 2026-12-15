#include "../src/game/dino/dino_game.h"
#include "../src/spectator/frame_protocol.h"
#include <cmath>
#include <iostream>
#include <string>

namespace {
bool CapturesGame() {
  DinoGame game{GameConfig{}};
  game.SetDinoSpriteData({8, 8}, std::vector<std::uint8_t>(64, 1));
  const auto menu = game.CaptureFrame(128, 64, 64, 0);
  game.Update(0, true, false, 128, 64, false, false);
  const auto left = game.CaptureFrame(128, 64, 64, 0);
  const auto right = game.CaptureFrame(128, 64, 64, 120);
  game.Update(0.15f, false, true, 128, 64, false, false);
  const auto jump = game.CaptureFrame(128, 64, 64, 150);
  return menu.screen == ScreenState::Menu && menu.pose == DinoPose::Idle &&
         left.screen == ScreenState::Playing && left.pose == DinoPose::RunLeft &&
         left.dino.y == 56 && right.pose == DinoPose::RunRight &&
         jump.pose == DinoPose::Jump && jump.dino.y < 0;
}

bool ReadsSerialChunks() {
  DinoFrame frame{
      .width = 128,
      .height = 64,
      .groundY = 64,
      .score = 7,
      .difficulty = 2,
      .screen = ScreenState::Playing,
      .pose = DinoPose::Jump,
      .dino = {12.8f, -21.25f, 8, 8},
      .obstacleCount = 1,
  };
  frame.obstacles[0] = {35.2f, 55, 6, 9};
  spectator::FrameLine buffer;
  const std::string first{spectator::EncodeFrame(frame, buffer)};
  frame.screen = ScreenState::GameOver;
  frame.pose = DinoPose::Dead;
  frame.score = 8;
  std::string second{spectator::EncodeFrame(frame, buffer)};
  second.insert(second.size() - 1, 1, '\r');

  spectator::FrameReader reader;
  DinoFrame received;
  if (reader.Read("boot log\r\n" + first.substr(0, 10), received) ||
      !reader.Read(first.substr(10) + second, received)) {
    return false;
  }
  const std::string oversized = "DINO1" + std::string(buffer.size(), '0') + '\n';
  return received.screen == ScreenState::GameOver &&
         received.pose == DinoPose::Dead && received.score == 8 &&
         received.difficulty == 2 && received.width == 128 &&
         received.height == 64 && received.groundY == 64 &&
         received.dino.y == -21.25f && received.obstacleCount == 1 &&
         std::abs(received.obstacles[0].x - 35.2f) < 0.001f &&
         !reader.Read("DINO1 128 64 64 999 2 1 3 999\n" + oversized, received) &&
         received.score == 8 && reader.Read(first, received) &&
         received.score == 7;
}
} // namespace

int main() {
  if (!CapturesGame() || !ReadsSerialChunks()) {
    std::cerr << "Dino spectator frame or serial stream check failed\n";
    return 1;
  }
}
