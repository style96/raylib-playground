set(src "../../src")
idf_component_register(
  SRCS "main.cpp"
       "${src}/platform/link/dino_host.cpp"
       "${src}/platform/link/game_link.cpp"
       "${src}/game/dino/dino_game.cpp"
       "${src}/game/dino/Dino.cpp"
       "${src}/game/dino/Obstacle.cpp"
       "${src}/helpers/helper.cpp"
       "${src}/core/collider.cpp"
  PRIV_REQUIRES esp_driver_uart esp_hw_support esp_timer
)
target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_20)
