set(PLAYGROUND_SRC "${CMAKE_CURRENT_LIST_DIR}/../../..")

idf_component_register(
    SRCS
        "main.cpp"
        "spectator_stream.cpp"
        "${PLAYGROUND_SRC}/spectator/frame_protocol.cpp"
        "${PLAYGROUND_SRC}/game/dino/Dino.cpp"
        "${PLAYGROUND_SRC}/game/dino/Obstacle.cpp"
        "${PLAYGROUND_SRC}/game/dino/dino_game.cpp"
        "${PLAYGROUND_SRC}/core/collider.cpp"
        "${PLAYGROUND_SRC}/helpers/helper.cpp"
    PRIV_INCLUDE_DIRS
        "${PLAYGROUND_SRC}"
		PRIV_REQUIRES spi_flash esp_driver_i2c esp_lcd esp_driver_gpio esp_timer

)

target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_20)
