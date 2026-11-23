#pragma once
#include "blink_source.h"
#include <atomic>
#include <optional>
#include <smartspectra/smartspectra.h>

class SmartSpectraSource final : public BlinkSource {
public:
  SmartSpectraSource();
  ~SmartSpectraSource() override;

  [[nodiscard]] bool Start();
  [[nodiscard]] bool Poll(float deltaSeconds) override;

private:
  void HandleMetrics(const presage::smartspectra::Metrics &metrics);

  std::atomic<bool> blinkRequested_{false};
  bool wasDetected_{false};

  // SDK oturumu kapanırken callback'in kullandığı üyeler hâlâ geçerli.
  std::optional<presage::smartspectra::SmartSpectra> sdkSession;
};