#include "mock_blink_source.h"

#include <cmath>

namespace {
constexpr float blinkIntervalSeconds = 10.0f;
}

bool MockBlinkSource::Poll(float deltaSeconds) {
  elapsedSeconds_ += deltaSeconds;

  if (elapsedSeconds_ < blinkIntervalSeconds) {
    return false;
  }

  elapsedSeconds_ = std::fmod(elapsedSeconds_, blinkIntervalSeconds);
  return true;
}