#pragma once

#include "../../game/dino/dino_scene.h"
#include <string>

namespace game_link {

constexpr int baudRate = 460800;
constexpr int worldWidth = 1280;
constexpr int worldHeight = 720;
constexpr float groundY = worldHeight * 0.7f;

enum Action : unsigned { Start = 1, Jump = 2, Fall = 4, Blink = 8 };

std::string EncodeInput(unsigned actions);
bool DecodeInput(const std::string &line, unsigned &actions);
std::string EncodeScene(const DinoScene &scene);
bool DecodeScene(const std::string &line, DinoScene &scene);

// A newline ends a message. Skip an oversized line through its newline.
class LineReader {
public:
  bool Push(char byte);
  const std::string &Line() const { return line_; }

private:
  std::string line_;
  bool complete_ = false;
  bool overflow_ = false;
};

} // namespace game_link
