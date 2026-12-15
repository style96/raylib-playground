cmake_minimum_required(VERSION 3.22.1)
project(RaylibPlayground LANGUAGES C CXX)

option(PLAYGROUND_ENABLE_SMARTSPECTRA "Enable SmartSpectra camera input" OFF)
option(PLAYGROUND_ENABLE_ESP32_LINK "Enable the ESP32 serial client" OFF)
option(PLAYGROUND_BUILD_DESKTOP "Build the Raylib desktop application" ON)
include(CTest) # Defines the BUILD_TESTING option, enabled by default.

add_library(playground_helpers STATIC src/helpers/helper.cpp)
add_library(playground_collider STATIC src/core/collider.cpp)
add_library(playground_game STATIC
    src/game/dino/Dino.cpp
    src/game/dino/Obstacle.cpp
    src/game/dino/dino_game.cpp
)
target_compile_features(playground_game PRIVATE cxx_std_20)
target_link_libraries(playground_game
    PRIVATE playground_helpers playground_collider
)



if(PLAYGROUND_BUILD_DESKTOP)
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "Build Raylib Examples")
FetchContent_Declare(
	raylib
	URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

# main code
add_executable(raylib_playground src/platform/desktop/main.cpp
  src/platform/desktop/application.cpp
  src/rendering/blink_animation.cpp
  src/rendering/blink_overlay.cpp
  src/input/mock_blink_source.cpp
	src/platform/desktop/dino_assets.cpp
	src/platform/desktop/dino_renderer.cpp
  )

	add_custom_command(TARGET raylib_playground POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory
          "$<TARGET_FILE_DIR:raylib_playground>/assets/images"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/assets/images/dino0.png"
          "$<TARGET_FILE_DIR:raylib_playground>/assets/images/dino0.png"
  VERBATIM
)

target_compile_features(raylib_playground PRIVATE cxx_std_20)
target_link_libraries(raylib_playground PRIVATE raylib playground_game)

if(PLAYGROUND_ENABLE_ESP32_LINK)
  find_path(SERIALPORT_INCLUDE_DIR libserialport.h REQUIRED)
  find_library(SERIALPORT_LIBRARY NAMES serialport libserialport REQUIRED)
  target_sources(raylib_playground PRIVATE
    src/platform/desktop/remote_dino.cpp
    src/platform/link/game_link.cpp
  )
  target_include_directories(raylib_playground PRIVATE "${SERIALPORT_INCLUDE_DIR}")
  target_link_libraries(raylib_playground PRIVATE "${SERIALPORT_LIBRARY}")
  target_compile_definitions(raylib_playground PRIVATE PLAYGROUND_HAS_ESP32_LINK)
endif()

if(PLAYGROUND_ENABLE_SMARTSPECTRA)
  find_package(SmartSpectra CONFIG REQUIRED HINTS "$ENV{SMARTSPECTRA_SDK_PATH}")
  target_sources(raylib_playground PRIVATE src/input/smartspectra_source.cpp)
  target_link_libraries(raylib_playground PRIVATE SmartSpectra::SDK)
  target_compile_definitions(raylib_playground PRIVATE PLAYGROUND_HAS_SMARTSPECTRA)
endif()
endif()

if(BUILD_TESTING)
add_executable(game_link_test
  test/game_link_test.cpp
  src/platform/link/game_link.cpp
  src/platform/link/dino_host.cpp
)
target_link_libraries(game_link_test PRIVATE playground_game)
target_compile_features(game_link_test PRIVATE cxx_std_20)
add_test(NAME esp32_game_link COMMAND game_link_test)

# testing binary helpers
add_executable(cpp_test test/helpers-verification.cpp)
target_include_directories(cpp_test PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cpp_test PRIVATE playground_helpers)

# testing binary collider
add_executable(collider_test test/collider-test.cpp)
target_include_directories(collider_test PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(collider_test PRIVATE playground_collider)

# testing binary game
add_executable(dino_game_test test/dino_game_test.cpp)
target_include_directories(dino_game_test PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(dino_game_test PRIVATE playground_game)

add_test(NAME dino_game_screen_state_playing COMMAND dino_game_test screen_state_is_playing)
add_test(NAME dino_game_alpha_mask_is_empty COMMAND dino_game_test alpha_mask_is_empty)

add_test(NAME rand_float_in_range COMMAND cpp_test in_range)
add_test(NAME rand_float_same_bounds COMMAND cpp_test same_bounds)

add_test(NAME collider_edge_touch       COMMAND collider_test edge_touch)
add_test(NAME collider_transparent      COMMAND collider_test transparent)
add_test(NAME collider_fractional       COMMAND collider_test fractional)
add_test(NAME collider_invalid_mask     COMMAND collider_test invalid_mask)

endif()

