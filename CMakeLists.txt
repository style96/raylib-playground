cmake_minimum_required(VERSION 3.22.1)
project(RaylibPlayground LANGUAGES C CXX)

option(PLAYGROUND_ENABLE_SMARTSPECTRA "Enable SmartSpectra camera input" OFF)
option(PLAYGROUND_BUILD_DESKTOP "Build the Raylib desktop application" ON)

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

add_library(playground_frame_protocol STATIC src/spectator/frame_protocol.cpp)
target_compile_features(playground_frame_protocol PUBLIC cxx_std_20)

if(PLAYGROUND_BUILD_DESKTOP)
add_subdirectory(src/platform/desktop)
endif()

include(CTest) # Defines the BUILD_TESTING option, enabled by default.

if(BUILD_TESTING)
	add_subdirectory(test)
endif()

