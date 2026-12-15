#include "frame_protocol.h"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <limits>

namespace spectator {
namespace {
constexpr std::string_view prefix = "DINO1";
constexpr float unitsPerPixel = 100.0f;
constexpr int coordinateLimit = 1000000;

int EncodeCoordinate(float value) {
  if (!std::isfinite(value)) {
    return 0;
  }
  const float limit = static_cast<float>(coordinateLimit);
  return static_cast<int>(
      std::clamp(std::round(value * unitsPerPixel), -limit, limit));
}

char *WriteInt(char *out, int value) {
  *out++ = ' ';
  return std::to_chars(out, out + 11, value).ptr;
}

char *WriteRect(char *out, const playground::Rect &rect) {
  for (float value : {rect.x, rect.y, rect.width, rect.height}) {
    out = WriteInt(out, EncodeCoordinate(value));
  }
  return out;
}

bool ReadInt(std::string_view &line, int &value, int min, int max) {
  if (!line.starts_with(' ')) {
    return false;
  }
  line.remove_prefix(1);
  const auto end = line.data() + line.size();
  const auto result = std::from_chars(line.data(), end, value);
  if (result.ec != std::errc{} || value < min || value > max) {
    return false;
  }
  line.remove_prefix(result.ptr - line.data());
  return true;
}

bool ReadRect(std::string_view &line, playground::Rect &rect) {
  int x, y, width, height;
  if (!ReadInt(line, x, -coordinateLimit, coordinateLimit) ||
      !ReadInt(line, y, -coordinateLimit, coordinateLimit) ||
      !ReadInt(line, width, 0, coordinateLimit) ||
      !ReadInt(line, height, 0, coordinateLimit)) {
    return false;
  }
  rect = {x / unitsPerPixel, y / unitsPerPixel, width / unitsPerPixel,
          height / unitsPerPixel};
  return true;
}
} // namespace

std::string_view EncodeFrame(const DinoFrame &frame, FrameLine &buffer) {
  char *out = std::copy(prefix.begin(), prefix.end(), buffer.data());
  const int count = std::clamp(frame.obstacleCount, 0, DinoFrame::maxObstacles);
  for (int field : {frame.width, frame.height, frame.groundY, frame.score,
                    frame.difficulty, static_cast<int>(frame.screen),
                    static_cast<int>(frame.pose), count}) {
    out = WriteInt(out, field);
  }
  out = WriteRect(out, frame.dino);
  for (int index = 0; index < count; ++index) {
    out = WriteRect(out, frame.obstacles[index]);
  }
  *out++ = '\n';
  return {buffer.data(), static_cast<std::size_t>(out - buffer.data())};
}

bool DecodeFrame(std::string_view line, DinoFrame &frame) {
  if (line.ends_with('\n')) {
    line.remove_suffix(1);
  }
  if (line.ends_with('\r')) {
    line.remove_suffix(1);
  }
  if (!line.starts_with(prefix)) {
    return false;
  }
  line.remove_prefix(prefix.size());

  DinoFrame result;
  int screen, pose;
  if (!ReadInt(line, result.width, 1, 10000) ||
      !ReadInt(line, result.height, 1, 10000) ||
      !ReadInt(line, result.groundY, 0, result.height) ||
      !ReadInt(line, result.score, 0, std::numeric_limits<int>::max()) ||
      !ReadInt(line, result.difficulty, 1, std::numeric_limits<int>::max()) ||
      !ReadInt(line, screen, 0, static_cast<int>(ScreenState::GameOver)) ||
      !ReadInt(line, pose, 0, static_cast<int>(DinoPose::Dead)) ||
      !ReadInt(line, result.obstacleCount, 0, DinoFrame::maxObstacles) ||
      !ReadRect(line, result.dino)) {
    return false;
  }
  result.screen = static_cast<ScreenState>(screen);
  result.pose = static_cast<DinoPose>(pose);
  for (int index = 0; index < result.obstacleCount; ++index) {
    if (!ReadRect(line, result.obstacles[index])) {
      return false;
    }
  }
  if (!line.empty()) {
    return false;
  }
  frame = result;
  return true;
}

bool FrameReader::Read(std::string_view bytes, DinoFrame &latest) {
  bool updated = false;
  for (char byte : bytes) {
    if (byte == '\n') {
      if (!overflow_ && DecodeFrame({line_.data(), length_}, latest)) {
        updated = true;
      }
      length_ = 0;
      overflow_ = false;
    } else if (length_ == line_.size()) {
      overflow_ = true;
    } else {
      line_[length_++] = byte;
    }
  }
  return updated;
}

} // namespace spectator
