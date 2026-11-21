#include "blink_animation.h"

#include <algorithm>
#include <cmath>

namespace {
constexpr float closingSeconds = 0.060f;
constexpr float closedSeconds = 0.020f;
constexpr float openingSeconds = 0.100f;

float SmoothStep(float progress) {
  const float t = std::clamp(progress, 0.0f, 1.0f);
  return t * t * (3.0f - 2.0f * t);
}
} // namespace

void BlinkAnimation::Update(float deltaSeconds, bool blinkRequested) {
  if (blinkRequested) {
    state_ = State::Closing;
    elapsedInState_ = 0.0f;
    return;
  }

  if (state_ == State::Open || !std::isfinite(deltaSeconds) ||
      deltaSeconds < 0.0f) {
    return;
  }

  elapsedInState_ += deltaSeconds;

  switch (state_) {
  case State::Open:
    break;

  case State::Closing:
    if (elapsedInState_ >= closingSeconds) {
      elapsedInState_ -= closingSeconds;
      state_ = State::Closed;
    }
    break;

  case State::Closed:
    if (elapsedInState_ < closedSeconds) {
      break;
    }
    elapsedInState_ -= closedSeconds;
    state_ = State::Opening;

  case State::Opening:
    if (elapsedInState_ >= openingSeconds) {
      state_ = State::Open;
      elapsedInState_ = 0.0f;
    }
    break;
  }
}

float BlinkAnimation::Closure() const {
  constexpr float fullyOpen = 0.0f;
  constexpr float fullyClosed = 1.0f;

  switch (state_) {
  case State::Open:
    return fullyOpen;

  case State::Closing: {
    const float closingProgress = elapsedInState_ / closingSeconds;
    return SmoothStep(closingProgress);
  }

  case State::Closed:
    return fullyClosed;

  case State::Opening: {
    const float openingProgress = elapsedInState_ / openingSeconds;
    const float remainingClosure = fullyClosed - openingProgress;
    return SmoothStep(remainingClosure);
  }
  }
  return fullyOpen;
}
