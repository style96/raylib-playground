#pragma once

#include "game/dino/dino_frame.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

class SpectatorStream {
public:
  void Start();
  void Publish(const DinoFrame &frame) const;

private:
  QueueHandle_t frames_{};
};
