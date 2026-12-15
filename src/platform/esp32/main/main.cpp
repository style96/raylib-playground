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
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
enum {
  OLED_WIDTH = 128,
  OLED_HEIGHT = 64,
  SCREEN_PAGES = OLED_HEIGHT / 8,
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
using Page = std::array<uint8_t, OLED_WIDTH>;
using Framebuffer = std::array<Page, SCREEN_PAGES>;

Framebuffer framebuffer{};
Framebuffer previous_fb{};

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

/// @brief Clears all pixels in the framebuffer.
static inline void gfx_clear(void) { framebuffer.fill(Page{}); }

/// @brief Sets one framebuffer pixel. Coordinates outside the display are
/// ignored.
/// @param x Pixel column measured from the left edge.
/// @param y Pixel row measured from the top edge.
static inline void gfx_pixel(int x, int y) {
  if (x < 0 || x >= OLED_WIDTH || y < 0 || y >= OLED_HEIGHT) {
    return;
  }
  const int page = y / 8;
  const int bit = y % 8;
  const uint8_t mask = (1U << bit);
  framebuffer[page][x] |= mask;
}
/// @brief Fills a rectangle in the framebuffer, clipping it to the display
/// bounds.
/// @param x Left edge of the rectangle in pixels.
/// @param y Top edge of the rectangle in pixels.
/// @param w Rectangle width in pixels.
/// @param h Rectangle height in pixels.
static inline void gfx_fill_rectangle(int x, int y, int w, int h) {
  if (x + w < 0 || y + h < 0 || x >= OLED_WIDTH || y >= OLED_HEIGHT || w <= 0 ||
      h <= 0) {
    return;
  }
  if (x + w >= OLED_WIDTH) {
    w = OLED_WIDTH - x;
  }
  if (y + h >= OLED_HEIGHT) {
    h = OLED_HEIGHT - y;
  }
  if (x < 0) {
    w = w + x;
    x = 0;
  }
  if (y < 0) {
    h = h + y;
    y = 0;
  }
  for (int j = y; j < y + h; j++)
    for (int i = x; i < x + w; i++) {
      gfx_pixel(i, j);
    }
}

/// @brief Sends the entire framebuffer to the OLED.
/// @param panel Initialized OLED panel handle.
/// @note If dirty updates follow, the caller must synchronize previous_fb.
void oled_flush(esp_lcd_panel_handle_t panel) {
  ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(panel, 0, 0, OLED_WIDTH,
                                            OLED_HEIGHT, &framebuffer[0][0]));
}
/// @brief Sends the span from the first to the last changed column in each
/// dirty OLED page.
/// @param panel Initialized OLED panel handle.
/// @pre previous_fb matches the frame currently shown on the OLED.
/// @post previous_fb matches framebuffer.
void oled_flush_dirty(esp_lcd_panel_handle_t panel) {
  for (int page = 0; page < SCREEN_PAGES; page++) {
    const auto &curr = framebuffer[page];
    auto &prev = previous_fb[page];
    const auto first =
        std::mismatch(curr.cbegin(), curr.cend(), prev.cbegin()).first;

    if (first == curr.cend()) {
      continue;
    }
    const auto end = std::mismatch(curr.crbegin(), curr.crend(), prev.crbegin())
                         .first.base();
    const int x_start = static_cast<int>(first - curr.cbegin());
    const int x_end = static_cast<int>(end - curr.cbegin());
    const int y_start = page * 8;
    ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(
        panel, x_start, y_start, x_end, y_start + 8, curr.data() + x_start));

    std::copy(first, end, prev.begin() + x_start);
  }
}

/// @brief Draws the dino and obstacles into the framebuffer and refreshes the
/// OLED.
/// @param panel Initialized OLED panel handle.
/// @param dinoBounds Dino position and dimensions in pixels.
/// @param obstacles Obstacles to draw using their current bounds.
/// @param forceRefresh If true, sends the full frame. Otherwise, sends dirty
/// spans.
/// @pre For a dirty refresh, previous_fb matches the frame currently shown on
/// the OLED.
void drawGame_dirty(esp_lcd_panel_handle_t panel,
                    const playground::Rect dinoBounds,
                    const std::vector<Obstacle> &obstacles,
                    bool forceRefresh = false) {

  gfx_clear();
  gfx_fill_rectangle(dinoBounds.x, dinoBounds.y, dinoBounds.width,
                     dinoBounds.height);

  for (const auto &obstacle : obstacles) {
    const auto bounds = obstacle.getBounds();
    gfx_fill_rectangle(bounds.x, bounds.y, bounds.width, bounds.height);
  }

  if (forceRefresh) {
    ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(panel, 0, 0, OLED_WIDTH,
                                              OLED_HEIGHT, &framebuffer[0][0]));
    previous_fb = framebuffer;
    return;
  }

  oled_flush_dirty(panel);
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

  esp_lcd_panel_handle_t panel = init_oled();
  init_buttons();

  button_t right_button = {
      .pin = RIGHT_BUTTON_PIN,
      .stable_level = 1,
      .previous_sample = 1,
  };
  gfx_clear();
  oled_flush(panel);
  previous_fb = framebuffer;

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
      drawGame_dirty(panel, dino_game.GetDinoBounds(), dino_game.GetObstacles(),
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
