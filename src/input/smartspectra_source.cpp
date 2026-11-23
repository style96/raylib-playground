#include "smartspectra_source.h"

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>

#include <smartspectra/messages/metric_types.pb.h>
#include <smartspectra/messages/metrics.h>
#include <smartspectra/smartspectra_config.h>

namespace spectra = presage::smartspectra;

namespace {
std::optional<std::string> GetEnvironmentVariable(const char *name) {
#ifdef _MSC_VER
  char *value = nullptr;
  size_t valueSize = 0;
  if (_dupenv_s(&value, &valueSize, name) != 0 || value == nullptr ||
      *value == '\0') {
    free(value);
    return std::nullopt;
  }

  std::string result(value);
  free(value);
  return result;
#else
  const char *value = std::getenv(name);
  if (value == nullptr || *value == '\0') {
    return std::nullopt;
  }
  return std::string(value);
#endif
}
} // namespace

SmartSpectraSource::SmartSpectraSource() {
  const auto apiKey = GetEnvironmentVariable("SMARTSPECTRA_API_KEY");
  if (!apiKey) {
    return;
  }

  spectra::SmartSpectraConfig config;
  config.api_key = *apiKey;
  config.requested_metrics = {
      spectra::MetricType::CHEST_BREATHING,
      spectra::MetricType::BLINKING,
  };

  auto &sdk = sdkSession.emplace(config);
  sdk.SetOnMetrics(
      [this](const spectra::Metrics &metrics, std::int64_t /*timestamp*/) {
        HandleMetrics(metrics);
      });
}

bool SmartSpectraSource::Start() {
  if (!sdkSession) {
    std::cerr << "Set SMARTSPECTRA_API_KEY before running this program.\n";
    return false;
  }

  if (const auto error =
          sdkSession->UseCamera(spectra::CameraSelection::Default()).Build();
      !error.ok()) {
    std::cerr << error.FullMessage() << '\n';
    return false;
  }

  if (const auto error = sdkSession->Start(); !error.ok()) {
    std::cerr << error.FullMessage() << '\n';
    return false;
  }

  return true;
}

void SmartSpectraSource::HandleMetrics(const spectra::Metrics &metrics) {
  if (!metrics.has_face() || metrics.face().blinking_size() == 0) {
    return;
  }

  const auto &face = metrics.face();
  const bool detected = face.blinking(face.blinking_size() - 1).detected();

  if (detected && !wasDetected_) {
    blinkRequested_.store(true);
  }

  wasDetected_ = detected;
}

bool SmartSpectraSource::Poll(float /*deltaSeconds*/) {
  return blinkRequested_.exchange(false);
}

SmartSpectraSource::~SmartSpectraSource() {
  if (sdkSession) {
    if (const auto error = sdkSession->Stop(); !error.ok()) {
      std::cerr << error.FullMessage() << '\n';
    }
  }
}