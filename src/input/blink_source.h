#pragma once

class BlinkSource {
public:
  virtual ~BlinkSource() = default;

  [[nodiscard]] virtual bool Poll(float deltaSeconds) = 0;
};