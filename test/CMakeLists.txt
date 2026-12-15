# testing binary helpers
add_executable(cpp_test helpers-verification.cpp)
target_include_directories(cpp_test PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(cpp_test PRIVATE playground_helpers)

# testing binary collider
add_executable(collider_test collider-test.cpp)
target_include_directories(collider_test PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(collider_test PRIVATE playground_collider)

# testing binary game
add_executable(dino_game_test dino_game_test.cpp)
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

add_executable(spectator_test spectator_test.cpp)
target_link_libraries(spectator_test PRIVATE playground_game playground_frame_protocol)
add_test(NAME spectator_live_frames COMMAND spectator_test)
