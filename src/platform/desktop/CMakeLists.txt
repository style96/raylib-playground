include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "Build Raylib Examples")
FetchContent_Declare(
	raylib
	URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

# main code
add_executable(raylib_playground main.cpp
  application.cpp
  ../../rendering/blink_animation.cpp
  ../../rendering/blink_overlay.cpp
  ../../input/mock_blink_source.cpp
	dino_assets.cpp
	dino_renderer.cpp
  )

	add_custom_command(TARGET raylib_playground POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory
          "$<TARGET_FILE_DIR:raylib_playground>/assets/images"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${PROJECT_SOURCE_DIR}/assets/images/dino0.png"
          "$<TARGET_FILE_DIR:raylib_playground>/assets/images/dino0.png"
  VERBATIM
)

target_compile_features(raylib_playground PRIVATE cxx_std_20)
target_link_libraries(raylib_playground PRIVATE raylib playground_game)

add_executable(dino_spectator spectator_main.cpp serial_port.cpp)
target_link_libraries(dino_spectator PRIVATE raylib playground_frame_protocol)
set(spectator_assets "${PROJECT_SOURCE_DIR}/assets/images")
add_custom_target(dino_spectator_assets
  COMMAND ${CMAKE_COMMAND} -E make_directory
          "$<TARGET_FILE_DIR:dino_spectator>/assets/spectator"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${spectator_assets}/dino0.png" "${spectator_assets}/dino1.png"
          "${spectator_assets}/dino2.png" "${spectator_assets}/dead.png"
          "$<TARGET_FILE_DIR:dino_spectator>/assets/spectator"
  VERBATIM
)
add_dependencies(dino_spectator dino_spectator_assets)

if(PLAYGROUND_ENABLE_SMARTSPECTRA)
  find_package(SmartSpectra CONFIG REQUIRED HINTS "$ENV{SMARTSPECTRA_SDK_PATH}")
  target_sources(raylib_playground PRIVATE ../../input/smartspectra_source.cpp)
  target_link_libraries(raylib_playground PRIVATE SmartSpectra::SDK)
  target_compile_definitions(raylib_playground PRIVATE PLAYGROUND_HAS_SMARTSPECTRA)
endif()
