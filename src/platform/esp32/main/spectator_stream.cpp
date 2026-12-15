#include "spectator_stream.h"
#include "esp_log.h"
#include "freertos/task.h"
#include "spectator/frame_protocol.h"
#include <cstdio>
#include <type_traits>

namespace {
constexpr char tag[] = "spectator";
static_assert(std::is_trivially_copyable_v<DinoFrame>);

void SendFrames(void *context) {
  const auto frames = static_cast<QueueHandle_t>(context);
  spectator::FrameLine buffer;
  DinoFrame frame;
  while (true) {
    if (xQueueReceive(frames, &frame, portMAX_DELAY) == pdTRUE) {
      const auto line = spectator::EncodeFrame(frame, buffer);
      std::fwrite(line.data(), 1, line.size(), stdout);
      std::fflush(stdout);
    }
  }
}
} // namespace

void SpectatorStream::Start() {
  frames_ = xQueueCreate(1, sizeof(DinoFrame));
  if (frames_ && xTaskCreate(SendFrames, tag, 4096, frames_,
                             tskIDLE_PRIORITY + 1, nullptr) == pdPASS) {
    return;
  }
  if (frames_) {
    vQueueDelete(frames_);
    frames_ = nullptr;
  }
  ESP_LOGW(tag, "Could not start live spectator stream");
}

void SpectatorStream::Publish(const DinoFrame &frame) const {
  if (frames_) {
    // Slow serial output can skip an old frame without delaying the game.
    xQueueOverwrite(frames_, &frame);
  }
}
