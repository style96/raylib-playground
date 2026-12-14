#include "../src/core/math_types.h"
#include "../src/game/dino/dino_game.h"
#include "../src/game/dino/game_config.h"
#include <iostream>

using namespace playground;
namespace {
const char *ToString(ScreenState state) {
  switch (state) {
  case ScreenState::Menu:
    return "Menu";
  case ScreenState::Playing:
    return "Playing";
  case ScreenState::GameOver:
    return "GameOver";
  }

  return "Unknown";
}

int TestIsStatePlaying() {
  DinoGame game{GameConfig{}};
  if (game.GetScreenState() != ScreenState::Menu) {
    return 1;
  }
  game.SetDinoSpriteData({2.0f, 2.0f}, {1, 1, 1, 1});
  constexpr float dt = 1.0f / 60.0f;
  game.Update(dt, /*enterPressed=*/true, /*jumpPressed=*/false,
              /*screenWidth=*/800.0f, /*groundY=*/300.0f,
              /*blinkDetected=*/false, /*downPressed=*/false);
  if (game.GetScreenState() != ScreenState::Playing) {
    std::cerr << "expected screen state is Playing, got "
              << ToString(game.GetScreenState()) << '\n';
    return 1;
  }
  const auto bounds = game.GetDinoBounds();

  if (bounds.x != 80 || bounds.y != 298 || game.GetDinoBounds().width != 2 ||
      bounds.height != 2) {
    std::cerr << "expected Dino Bounds {80, 298, 2, 2}, got {" << bounds.x
              << "," << bounds.y << "," << bounds.width << "," << bounds.height
              << "}" << '\n';
    return 1;
  }
  return 0;
}

int TestAlphaMaskEmpty() {
  DinoGame game{GameConfig{}};
  Vec2 sourceSize{2.0f, 2.0f};
  std::vector<std::uint8_t> alphaMask{};
  game.SetDinoSpriteData(sourceSize, alphaMask);
  constexpr float dt = 1.0f / 60.0f;
  game.Update(dt, /*enterPressed=*/true, /*jumpPressed=*/false,
              /*screenWidth=*/800.0f, /*groundY=*/300.0f,
              /*blinkDetected=*/false, /*downPressed=*/false);
  if (game.GetScreenState() != ScreenState::Menu) {
    std::cerr << "expected screen state is Menu, got "
              << ToString(game.GetScreenState()) << '\n';
    return 1;
  }
  return 0;
}

int TestScaledDinoAndScoreTiming() {
  DinoGame game{GameConfig{}};
  game.SetDinoSpriteData({2.0f, 2.0f}, {1, 1, 1, 1}, 1.5f);
  constexpr float worldWidth = 1280.0f;
  constexpr float groundY = 300.0f;
  game.Update(0.0f, true, false, worldWidth, groundY, false, false);

  const auto bounds = game.GetDinoBounds();
  if (game.GetScreenState() != ScreenState::Playing || bounds.width != 3.0f ||
      bounds.height != 3.0f || bounds.y != groundY - bounds.height) {
    std::cerr << "Expected scaled Dino to start on the ground\n";
    return 1;
  }

  game.Update(1.25f, false, false, worldWidth, groundY, false, false);
  if (game.GetScore() != 2) {
    std::cerr << "Expected two points from a single long update\n";
    return 1;
  }
  game.Update(0.25f, false, false, worldWidth, groundY, false, false);
  if (game.GetScore() != 3) {
    std::cerr << "Expected the remaining time to count in the next update\n";
    return 1;
  }
  return 0;
}
} // namespace

int main(int argc, char const *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: dino game test "
                 "<screen_state_is_playing|alpha_mask_is_empty>\n";
    return 1;
  }
  const std::string testCase = argv[1];

  if (testCase == "screen_state_is_playing") {
    const int defaultRound = TestIsStatePlaying();
    const int scaledRound = TestScaledDinoAndScoreTiming();
    return defaultRound || scaledRound;
  }
  if (testCase == "alpha_mask_is_empty") {
    return TestAlphaMaskEmpty();
  }
  std::cerr << "Unknown test case: " << testCase << '\n';
  return 1;
}
