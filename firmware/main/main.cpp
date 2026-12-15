#include "../../src/platform/link/dino_host.h"

#include "driver/uart.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern "C" void app_main() {
  constexpr auto port = UART_NUM_0;
  uart_config_t config{};
  config.baud_rate = game_link::baudRate;
  config.data_bits = UART_DATA_8_BITS;
  config.parity = UART_PARITY_DISABLE;
  config.stop_bits = UART_STOP_BITS_1;
  config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
  config.source_clk = UART_SCLK_DEFAULT;
  ESP_ERROR_CHECK(uart_param_config(port, &config));
  ESP_ERROR_CHECK(uart_set_pin(port, 1, 3, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
  ESP_ERROR_CHECK(uart_driver_install(port, 2048, 2048, 0, nullptr, 0));

  game_link::DinoHost host;
  constexpr int tickUs = 1000000 / game_link::DinoHost::ticksPerSecond;
  auto nextTick = esp_timer_get_time();
  bool sendScene = true;
  for (;;) {
    const auto now = esp_timer_get_time();
    if (now < nextTick) {
      vTaskDelay(1);
      continue;
    }
    // Skip missed deadlines after a stall to keep the loop responsive.
    nextTick += tickUs;
    if (nextTick <= now) {
      nextTick = now + tickUs;
    }

    char buffer[256];
    const int count = uart_read_bytes(port, buffer, sizeof(buffer), 0);
    for (int i = 0; i < count; ++i) {
      host.Receive(buffer[i]);
    }
    host.Tick();

    if (sendScene) {
      const auto scene = game_link::EncodeScene(host.Scene());
      uart_write_bytes(port, scene.data(), scene.size());
    }
    sendScene = !sendScene;
  }
}
