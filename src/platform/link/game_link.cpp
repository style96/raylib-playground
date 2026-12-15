#include "game_link.h"

#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <utility>

namespace game_link {
namespace {
constexpr int allActions = Start | Jump | Fall | Blink;
constexpr int maxObstacles = 16;
constexpr std::size_t maxLineLength = 1024;

std::istringstream Read(const std::string &line) {
  std::istringstream input(line);
  input.imbue(std::locale::classic());
  return input;
}

bool Finished(std::istream &input) {
  return (input >> std::ws).eof();
}

void WriteRect(std::ostream &out, const playground::Rect &rect) {
  out << ' ' << rect.x << ' ' << rect.y << ' ' << rect.width << ' '
      << rect.height;
}

bool ReadRect(std::istream &in, playground::Rect &rect) {
  return (in >> rect.x >> rect.y >> rect.width >> rect.height) &&
         std::isfinite(rect.x) && std::isfinite(rect.y) &&
         std::isfinite(rect.width) && std::isfinite(rect.height) &&
         rect.width >= 0 && rect.height >= 0;
}
} // namespace

std::string EncodeInput(unsigned actions) {
  return "I1 " + std::to_string(actions) + '\n';
}

bool DecodeInput(const std::string &line, unsigned &actions) {
  auto in = Read(line);
  std::string kind;
  int value;
  if (!(in >> kind >> value) || kind != "I1" || value < 0 ||
      value > allActions ||
      !Finished(in)) {
    return false;
  }
  actions = static_cast<unsigned>(value);
  return true;
}

std::string EncodeScene(const DinoScene &scene) {
  std::ostringstream out;
  out.imbue(std::locale::classic());
  out << "S1 " << static_cast<int>(scene.state) << ' ' << scene.difficulty
      << ' ' << scene.score << ' ' << scene.obstacles.size();
  // One decimal place is sufficient for rendering.
  out << std::fixed << std::setprecision(1);
  WriteRect(out, scene.dino);
  for (const auto &obstacle : scene.obstacles) {
    WriteRect(out, obstacle);
  }
  out << '\n';
  return out.str();
}

bool DecodeScene(const std::string &line, DinoScene &scene) {
  auto in = Read(line);
  DinoScene next;
  std::string kind;
  int state;
  int count;
  if (!(in >> kind >> state >> next.difficulty >> next.score >> count) ||
      kind != "S1" || state < 0 || state > 2 || count < 0 ||
      count > maxObstacles || next.difficulty < 1 || next.score < 0 || !ReadRect(in, next.dino)) {
    return false;
  }

  next.state = static_cast<ScreenState>(state);
  next.obstacles.resize(count);
  for (auto &obstacle : next.obstacles) {
    if (!ReadRect(in, obstacle)) {
      return false;
    }
  }
  if (!Finished(in)) {
    return false;
  }
  scene = std::move(next);
  return true;
}

bool LineReader::Push(char byte) {
  if (complete_) {
    line_.clear();
    complete_ = false;
  }
  if (byte == '\n') {
    complete_ = !overflow_;
    overflow_ = false;
    return complete_;
  }
  if (!overflow_) {
    if (line_.size() == maxLineLength) {
      line_.clear();
      overflow_ = true;
    } else {
      line_ += byte;
    }
  }
  return false;
}
} // namespace game_link
