#pragma once
#include "blink_source.h"
#include <smartspectra/messages/metric_types.pb.h>
#include <smartspectra/messages/metrics.h>
#include <smartspectra/smartspectra.h>
#include <smartspectra/smartspectra_config.h>
#include <string>

class SmartSpectraSource final : public BlinkSource {
public:
  SmartSpectraSource();
  ~SmartSpectraSource();
  [[nodiscard]] bool Poll(float deltaSeconds) override;

private:
  std::atomic<bool> blinkRequested_{false};
  std::optional<presage::smartspectra::SmartSpectra> sdkSession;

  std::string api_key;
  std::string ResolveApiKey();
};