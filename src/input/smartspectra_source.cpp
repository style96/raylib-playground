#include "smartspectra_source.h"
#include <iostream>

SmartSpectraSource::SmartSpectraSource() {
  api_key = ResolveApiKey();
  if (api_key.empty()) {
    std::cerr << "Set SMARTSPECTRA_API_KEY before running this program.\n";
    return;
  }
  presage::smartspectra::SmartSpectraConfig config;
  config.api_key = api_key;
  config.requested_metrics = {
      presage::smartspectra::MetricType::CHEST_BREATHING};
  config.AddMetrics({presage::smartspectra::MetricType::BLINKING});
  auto &sdk = sdkSession.emplace(config);
  sdk.SetOnMetrics(
      [this, wasDetected = false](const presage::smartspectra::Metrics &metrics,
                                  std::int64_t) mutable {
        if (!metrics.has_face())
          return;

        if (metrics.has_face() && metrics.face().blinking_size() > 0) {
          const auto &blinking =
              metrics.face().blinking(metrics.face().blinking_size() - 1);
          const bool detected = blinking.detected();
          // std::cout << "Blinking: " << detected << '\n';
          if (detected && !wasDetected) {
            blinkRequested_.store(true);
          }
          wasDetected = detected;
        }
      });

  if (const auto error =
          sdk.UseCamera(presage::smartspectra::CameraSelection::Default())
              .Build();
      !error.ok()) {
    std::cerr << error.FullMessage() << '\n';
    return;
  }

  if (const auto error = sdk.Start(); !error.ok()) {
    std::cerr << error.FullMessage() << '\n';
    return;
  }
}

SmartSpectraSource::~SmartSpectraSource() {
  if (sdkSession) {
    if (const auto error = sdkSession->Stop(); !error.ok()) {
      std::cerr << error.FullMessage() << '\n';
      return;
    }
  }
}

bool SmartSpectraSource::Poll(float deltaSeconds) {
  return blinkRequested_.exchange(false);
}

std::string SmartSpectraSource::ResolveApiKey() {
  if (const char *key = std::getenv("SMARTSPECTRA_API_KEY")) {
    return key;
  }
  return {};
}