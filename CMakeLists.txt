cmake_minimum_required(VERSION 3.22.1)
project(RaylibPlayground LANGUAGES C CXX)
find_package(SmartSpectra CONFIG REQUIRED HINTS "$ENV{SMARTSPECTRA_SDK_PATH}")
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "Build Raylib Examples")
FetchContent_Declare(
	raylib
	URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(raylib_playground src/main.cpp
  src/app/application.cpp
  src/rendering/blink_animation.cpp
  src/rendering/blink_overlay.cpp
  src/input/mock_blink_source.cpp
  src/game/dino/Obstacle.cpp
  src/helpers/helper.cpp
  src/game/dino/Dino.cpp
  src/game/dino/dino_game.cpp
  src/input/smartspectra_source.cpp
  src/helpers/collider.cpp
  )
target_compile_features(raylib_playground PRIVATE cxx_std_20)
target_link_libraries(raylib_playground PRIVATE SmartSpectra::SDK raylib)