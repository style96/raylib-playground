#pragma once
#include "blink_source.h"
#include <atomic>
#include <cstdint>
#include <mutex>
#include <optional>
#include <vector>
#include <smartspectra/smartspectra.h>

class SmartSpectraSource final : public BlinkSource {
public:
  struct PreviewFrame {
    int width{};
    int height{};
    std::vector<std::uint8_t> rgb;
  };

  SmartSpectraSource();
  ~SmartSpectraSource() override;

  [[nodiscard]] bool Start();
  [[nodiscard]] bool Poll(float deltaSeconds) override;
  [[nodiscard]] bool TakePreviewFrame(PreviewFrame &frame);

private:
  void HandleMetrics(const presage::smartspectra::Metrics &metrics);
  void HandlePreviewFrame(const presage::smartspectra::FrameBuffer &frame);

  std::atomic<bool> blinkRequested_{false};
  bool wasDetected_{false};
  std::mutex previewMutex_;
  PreviewFrame previewFrame_;
  bool previewReady_{false};

  // SDK oturumu kapanırken callback'in kullandığı üyeler hâlâ geçerli.
  std::optional<presage::smartspectra::SmartSpectra> sdkSession;
};
