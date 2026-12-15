#pragma once

#include "../game/dino/dino_frame.h"
#include <cstddef>
#include <string_view>

namespace spectator {

constexpr int baudRate = 115200;
// Header, newline, and room for a separator plus 11 characters per integer.
constexpr std::size_t maxLineSize = 8 + 12 * (12 + 4 * DinoFrame::maxObstacles);
using FrameLine = std::array<char, maxLineSize>;

std::string_view EncodeFrame(const DinoFrame &frame, FrameLine &buffer);
bool DecodeFrame(std::string_view line, DinoFrame &frame);

class FrameReader {
public:
  // Serial reads can split one line or return several lines. Keep the latest.
  bool Read(std::string_view bytes, DinoFrame &latest);

private:
  FrameLine line_{};
  std::size_t length_{};
  bool overflow_{};
};

} // namespace spectator
