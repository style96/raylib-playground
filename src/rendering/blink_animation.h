#pragma once

class BlinkAnimation {

public:
  void Update(float deltaSeconds, bool blinkRequested);
  [[nodiscard]] float Closure() const;

private:
  enum class State { Open, Closing, Closed, Opening };

  State state_ = State::Open;
  float elapsedInState_ = 0.0f;
};