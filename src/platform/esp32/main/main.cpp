#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_lcd_io_i2c.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_ssd1306.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "game/dino/dino_game.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>

enum {
  OLED_WIDTH = 128,
  OLED_HEIGHT = 64,
  OLED_ADDRESS = 0x3C,
  SQUARE_SIZE = 8,
  PLAYER_Y = OLED_HEIGHT - SQUARE_SIZE,
  OBSTACLE_X = (OLED_WIDTH - SQUARE_SIZE) / 2,
  MOVE_STEP = 4,
  FALL_STEP = 4,
  FALL_INTERVAL_MS = 200,
  BUTTON_POLL_MS = 20,
};

static const gpio_num_t RIGHT_BUTTON_PIN = GPIO_NUM_18;
static const gpio_num_t LEFT_BUTTON_PIN = GPIO_NUM_19;

typedef struct {
  gpio_num_t pin;
  int stable_level;
  int previous_sample;
} button_t;

static esp_lcd_panel_handle_t init_oled(void) {

  i2c_master_bus_config_t bus_config{};
  bus_config.i2c_port = I2C_NUM_0;
  bus_config.sda_io_num = GPIO_NUM_21;
  bus_config.scl_io_num = GPIO_NUM_22;
  bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
  bus_config.glitch_ignore_cnt = 7;
  bus_config.flags.enable_internal_pullup = true;

  i2c_master_bus_handle_t bus;
  ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus));

  esp_lcd_panel_io_i2c_config_t io_config{};
  io_config.dev_addr = OLED_ADDRESS;
  io_config.scl_speed_hz = 400000;
  io_config.transaction_timeout_ms = 250;
  io_config.control_phase_bytes = 1;
  io_config.dc_bit_offset = 6;
  io_config.lcd_cmd_bits = 8;
  io_config.lcd_param_bits = 8;

  esp_lcd_panel_io_handle_t io;
  ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(bus, &io_config, &io));

  esp_lcd_panel_dev_config_t panel_config{};
  panel_config.bits_per_pixel = 1;
  panel_config.reset_gpio_num = GPIO_NUM_NC;

  esp_lcd_panel_handle_t panel;
  ESP_ERROR_CHECK(esp_lcd_new_panel_ssd1306(io, &panel_config, &panel));
  ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
  ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
  ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel, true));

  return panel;
}

static void init_buttons(void) {
  const gpio_config_t config = {
      .pin_bit_mask = (1ULL << RIGHT_BUTTON_PIN) | (1ULL << LEFT_BUTTON_PIN),
      .mode = GPIO_MODE_INPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE,
  };

  ESP_ERROR_CHECK(gpio_config(&config));
}

static bool button_pressed(button_t *button) {
  int sample = gpio_get_level(button->pin);
  bool pressed = false;

  if (sample == button->previous_sample && sample != button->stable_level) {
    button->stable_level = sample;
    pressed = (sample == 0);
  }

  button->previous_sample = sample;
  return pressed;
}

static void fill_square(uint8_t *frame, int x, int y, int w, int h) {
  const int left = std::clamp<int>(x, 0, OLED_WIDTH);
  const int right = std::clamp<int>(x + w, 0, OLED_WIDTH);
  const int top = std::clamp<int>(y, 0, OLED_HEIGHT);
  const int bottom = std::clamp<int>(y + h, 0, OLED_HEIGHT);

  if (left >= right || top >= bottom) {
    return;
  }

  for (int row = top; row < bottom; ++row) {
    for (int col = left; col < right; ++col) {
      frame[(row / 8) * OLED_WIDTH + col] |= 1U << (row % 8);
    }
  }
}

void drawMenu(esp_lcd_panel_handle_t panel) {

  const uint8_t letter_g[3] = {0x7f, 0x49, 0x7b};
  const uint8_t letter_a[3] = {0x7f, 0x9, 0x7f};
  const uint8_t letter_m[5] = {0x7f, 0x3, 0xf, 0x3, 0x7f};
  const uint8_t letter_e[3] = {0x7f, 0x49, 0x49};
  const int scale = 5;

  static uint8_t frame[OLED_WIDTH * OLED_HEIGHT / 8];
  memset(frame, 0, sizeof(frame));

  for (int y = 0; y < 7 * scale; y++) {
    for (int x = 0; x < 3 * scale; x++) {
      if (letter_g[x / scale] & (1U << (y / scale))) {
        int screen_x = 20 + x;
        int screen_y = 16 + y;
        frame[(screen_y / 8) * OLED_WIDTH + screen_x] |= 1U << (screen_y % 8);
      }
      if (letter_a[x / scale] & (1U << (y / scale))) {
        int screen_x = 20 + scale * 4 + x;
        int screen_y = 16 + y;
        frame[(screen_y / 8) * OLED_WIDTH + screen_x] |= 1U << (screen_y % 8);
      }
      if (letter_m[x / 3] & (1U << (y / 3))) {
        int screen_x = 20 + scale * 8 + x;
        int screen_y = 16 + y;
        frame[(screen_y / 8) * OLED_WIDTH + screen_x] |= 1U << (screen_y % 8);
      }
      if (letter_e[x / scale] & (1U << (y / scale))) {
        int screen_x = 20 + scale * 12 + x;
        int screen_y = 16 + y;
        frame[(screen_y / 8) * OLED_WIDTH + screen_x] |= 1U << (screen_y % 8);
      }
    }
  }
  ESP_ERROR_CHECK(
      esp_lcd_panel_draw_bitmap(panel, 0, 0, OLED_WIDTH, OLED_HEIGHT, frame));
}

constexpr TickType_t framePeriodForFps(int targetFps) {
  return 1 + (configTICK_RATE_HZ - 1) / targetFps;
}
struct FrameTiming {
  TickType_t schedule;
  TickType_t period;
};

FrameTiming set_target_fps(int fps) {
  return {xTaskGetTickCount(), framePeriodForFps(fps)};
}

void drawWorld(esp_lcd_panel_handle_t panel, const playground::Rect dinoBounds,
               const std::vector<Obstacle> &obstacles,
               bool forceRefresh = false) {

  constexpr int pageHeight = 8;
  constexpr int frameSize = OLED_WIDTH * OLED_HEIGHT / 8;

  static uint8_t frame[frameSize]{};
  static uint8_t previousFrame[frameSize]{};
  static bool previousFrameValid = false;
  memset(frame, 0, sizeof(frame));
  fill_square(frame, dinoBounds.x, dinoBounds.y, dinoBounds.width,
              dinoBounds.height);

  for (const auto &obstacle : obstacles) {
    const auto bounds = obstacle.getBounds();
    fill_square(frame, bounds.x, bounds.y, bounds.width, bounds.height);
  }

  if (forceRefresh || !previousFrameValid) {
    ESP_ERROR_CHECK(
        esp_lcd_panel_draw_bitmap(panel, 0, 0, OLED_WIDTH, OLED_HEIGHT, frame));
    memcpy(previousFrame, frame, sizeof(frame));
    previousFrameValid = true;
    return;
  }

  // PAGE by PAGE -- Optimization for full screen sending framebuffer in every
  // frame
  for (int y = 0; y < OLED_HEIGHT; y += pageHeight) {
    const int offset = (y / pageHeight) * OLED_WIDTH;
    const uint8_t *currentPage = frame + offset;
    uint8_t *previousPage = previousFrame + offset;

    if (memcmp(currentPage, previousPage, OLED_WIDTH) == 0) {
      continue;
    }
    ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(panel, 0, y, OLED_WIDTH,
                                              y + pageHeight, currentPage));

    memcpy(previousPage, currentPage, OLED_WIDTH);
  }
}
extern "C" void app_main(void) {
  const GameConfig config{
      .minObstacleWidth = 6.0f,
      .maxObstacleWidth = 12.0f,
      .minObstacleHeight = 8.0f,
      .maxObstacleHeight = 16.0f,
      .obstacleSpeed = 60.0f,
  };
  DinoGame dino_game{config};
  int dif_lvl = dino_game.GetDifficultyLevel();

  esp_lcd_panel_handle_t panel = init_oled();
  init_buttons();

  button_t right_button = {
      .pin = RIGHT_BUTTON_PIN,
      .stable_level = 1,
      .previous_sample = 1,
  };
  TickType_t previous_tick = xTaskGetTickCount();
  dino_game.SetDinoSpriteData({8.0f, 8.0f}, std::vector<std::uint8_t>(64, 1));
  bool forceRefresh = true;
  ScreenState previousState = ScreenState::GameOver;
  // auto timing = set_target_fps(25);
  FrameTiming timing{xTaskGetTickCount(), pdMS_TO_TICKS(30)};
  while (1) {
    auto loopWhileStart = esp_timer_get_time();
    const TickType_t now = xTaskGetTickCount();
    const TickType_t elapsed_ticks = now - previous_tick;
    previous_tick = now;
    const float dt_seconds =
        static_cast<float>(elapsed_ticks) / configTICK_RATE_HZ;
    printf("dt_seconds %f \n", dt_seconds);
    bool right_pressed = button_pressed(&right_button);
    bool down_pressed = false;
    auto UpdateStart = esp_timer_get_time();
    dino_game.Update(dt_seconds, right_pressed, right_pressed, OLED_WIDTH,
                     OLED_HEIGHT, false, down_pressed);
    auto UpdateEnd = esp_timer_get_time();

    ScreenState currState = dino_game.GetScreenState();

    switch (currState) {
    case ScreenState::Menu:
      if (!(currState == previousState))
        drawMenu(panel);
      forceRefresh = true;
      break;

    case ScreenState::Playing:
      drawWorld(panel, dino_game.GetDinoBounds(), dino_game.GetObstacles(),
                forceRefresh);
      forceRefresh = false;
      // drawHud(game_.GetDifficultyLevel(), game_.GetScore());
      break;

    case ScreenState::GameOver:
      // drawWorld(panel, dino_game.GetDinoBounds(), dino_game.GetObstacles());
      //  drawHud(game_.GetDifficultyLevel(), game_.GetScore());
      //  drawGameOverOverlay(OLED_WIDTH, OLED_HEIGHT);
      if (!(currState == previousState))
        drawMenu(panel);
      forceRefresh = true;
      break;
    }
    previousState = currState;
    auto SwitchEnd = esp_timer_get_time();

    const auto UpdateUs = UpdateEnd - UpdateStart;
    const auto WhileLoopTillUpdateUs = UpdateStart - loopWhileStart;
    const auto SwitchUs = SwitchEnd - UpdateEnd;

    printf("game_update() :  %llu us, WhileLoopTillUpdateUs: %llu us , "
           "SwitchUs (drawWold): %llu us \n",
           UpdateUs, WhileLoopTillUpdateUs, SwitchUs);
    xTaskDelayUntil(&timing.schedule, timing.period);
  }
}
