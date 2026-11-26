#include "smartspectra_source.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <optional>
#include <string>
#include <utility>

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
  sdk.SetOnVideoOutput(
      [this](const spectra::FrameBuffer &frame, std::int64_t /*timestamp*/) {
        HandlePreviewFrame(frame);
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

void SmartSpectraSource::HandlePreviewFrame(const spectra::FrameBuffer &frame) {
  using spectra::PixelFormat;
  const bool rgb =
      frame.format == PixelFormat::kRGB || frame.format == PixelFormat::kRGBA;
  const bool bgr =
      frame.format == PixelFormat::kBGR || frame.format == PixelFormat::kBGRA;
  if ((!rgb && !bgr) || !frame.data || frame.width <= 0 || frame.height <= 0 ||
      frame.stride_bytes <= 0) {
    return;
  }

  const std::size_t channels =
      frame.format == PixelFormat::kRGBA || frame.format == PixelFormat::kBGRA
          ? 4
          : 3;
  const auto width = static_cast<std::size_t>(frame.width);
  const auto height = static_cast<std::size_t>(frame.height);
  const auto stride = static_cast<std::size_t>(frame.stride_bytes);
  const auto rowBytes = width * 3;
  if (stride < width * channels) {
    return;
  }

  // The SDK owns the incoming pixels, so copy them before returning.
  std::lock_guard lock(previewMutex_);
  previewFrame_.width = frame.width;
  previewFrame_.height = frame.height;
  previewFrame_.rgb.resize(rowBytes * height);
  for (std::size_t y = 0; y < height; ++y) {
    const auto *source = frame.data + y * stride;
    auto *destination = previewFrame_.rgb.data() + y * rowBytes;
    if (frame.format == PixelFormat::kRGB) {
      std::memcpy(destination, source, rowBytes);
      continue;
    }
    for (std::size_t x = 0; x < width; ++x) {
      destination[0] = source[bgr ? 2 : 0];
      destination[1] = source[1];
      destination[2] = source[bgr ? 0 : 2];
      source += channels;
      destination += 3;
    }
  }
  previewReady_ = true;
}

bool SmartSpectraSource::TakePreviewFrame(PreviewFrame &frame) {
  std::lock_guard lock(previewMutex_);
  if (!previewReady_) {
    return false;
  }
  std::swap(frame, previewFrame_);
  previewReady_ = false;
  return true;
}

SmartSpectraSource::~SmartSpectraSource() {
  if (sdkSession) {
    if (const auto error = sdkSession->Stop(); !error.ok()) {
      std::cerr << error.FullMessage() << '\n';
    }
  }
}
