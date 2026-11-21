#pragma once

#include "blink_source.h"

class MockBlinkSource final : public BlinkSource {
public:
  [[nodiscard]] bool Poll(float deltaSeconds) override;

private:
  float elapsedSeconds_ = 0.0f;
};