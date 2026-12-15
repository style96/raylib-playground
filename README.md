# raylib-playground

A C++ Dino-style game with a Raylib desktop application and an ESP32 prototype for a monochrome OLED. Both platforms use the same game and collision code in `src/game/` and `src/core/`. See [TODO.md](TODO.md) for the roadmap and pending verification.

| Build | Project root | Build output used below |
| --- | --- | --- |
| Windows desktop | Repository root | `out/build/desktop/x64-debug/` |
| Windows headless tests | Repository root | `out/build/desktop/x64-headless/` |
| ESP32 firmware | `src/platform/esp32/` | `out/build/esp32/` |

Clone the repository and run the commands below from the repository root. Each toolchain generates its own build files under `out/`.

## Windows desktop

Install Visual Studio or Visual Studio Build Tools with **Desktop development with C++**, CMake 3.22.1 or later, and Ninja. Open an **x64 Developer PowerShell for Visual Studio**. The first configure downloads Raylib, so it requires internet access.

```powershell
cmake --preset x64-debug -B out/build/desktop/x64-debug
cmake --build out/build/desktop/x64-debug --target raylib_playground
.\out\build\desktop\x64-debug\src\platform\desktop\raylib_playground.exe
```

The build copies the required sprite to `assets/images/` next to the executable. Press **Enter** to start or restart, **Up** to jump, **Down** to fall faster, or **Space** to simulate a blink.

The Debug preset runs without the SmartSpectra SDK. The Release preset enables SmartSpectra by default. To make a Release build with keyboard input, pass `-DPLAYGROUND_ENABLE_SMARTSPECTRA=OFF` when configuring.

```powershell
cmake --preset x64-release -B out/build/desktop/x64-release -DPLAYGROUND_ENABLE_SMARTSPECTRA=OFF
cmake --build out/build/desktop/x64-release --target raylib_playground
.\out\build\desktop\x64-release\src\platform\desktop\raylib_playground.exe
```

### SmartSpectra camera input

In Developer PowerShell, set `SMARTSPECTRA_SDK_PATH` to the directory containing `SmartSpectraConfig.cmake` before configuring. Set `SMARTSPECTRA_API_KEY` in the same shell before launching the application. This example uses a separate build directory and the `RelWithDebInfo` configuration.

```powershell
cmake --preset x64-debug -B out/build/desktop/x64-smartspectra -DPLAYGROUND_ENABLE_SMARTSPECTRA=ON -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build out/build/desktop/x64-smartspectra --target raylib_playground
.\out\build\desktop\x64-smartspectra\src\platform\desktop\raylib_playground.exe
```

### Headless tests

Use the same Windows toolchain to test the shared game, collision, helper, and spectator protocol code without Raylib.

```powershell
cmake --preset x64-debug -B out/build/desktop/x64-headless -DPLAYGROUND_BUILD_DESKTOP=OFF -DBUILD_TESTING=ON
cmake --build out/build/desktop/x64-headless
ctest --test-dir out/build/desktop/x64-headless --output-on-failure --no-tests=error
```

## ESP32 OLED prototype

Install [ESP-IDF v6.1.1](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32/get-started/index.html) and open an **ESP-IDF PowerShell** so that `idf.py` and the ESP32 toolchain are available. The project targets the original ESP32.

| Hardware | Connection |
| --- | --- |
| SSD1306 OLED, 128 × 64, I²C address `0x3C` | SDA to GPIO 21, SCL to GPIO 22, common GND, and VCC to the module's rated supply |
| Start, jump, and restart button | GPIO 18 to GND on press. The firmware enables the internal pull-up. |

The OLED draws the Dino and obstacles as rectangles. After a collision, the firmware shows the menu screen and waits for another press on GPIO 18.

Build the firmware from the repository root. The `set-target` command is for the initial setup in a clean clone because it regenerates the project's `sdkconfig`.

```powershell
$firmwareBuild = Join-Path (Get-Location).Path 'out/build/esp32'
idf.py -C src/platform/esp32 -B "$firmwareBuild" set-target esp32
idf.py -C src/platform/esp32 -B "$firmwareBuild" build
```

Connect the ESP32 over USB, replace `COM7` with its serial port, and flash the firmware.

```powershell
idf.py -C src/platform/esp32 -B "$firmwareBuild" -p COM7 flash monitor
```

Press **Ctrl+]** to exit the monitor. To rebuild after a code change, run the build command again. If you use VS Code instead of the terminal commands, open `src/platform/esp32/` as the ESP-IDF project and select your local ESP-IDF installation and serial port.

## Watch the ESP32 game in Raylib

Flash the ESP32 firmware from this branch and leave the board connected over USB. Close the ESP-IDF serial monitor so that the spectator can open the same port. The stream uses the ESP32's default UART console at **115200 baud, 8N1**.

From an x64 Developer PowerShell, build and run the spectator. Replace `COM7` with the port used to flash your board.

```powershell
cmake --preset x64-debug -B out/build/desktop/x64-debug
cmake --build out/build/desktop/x64-debug --target dino_spectator
.\out\build\desktop\x64-debug\src\platform\desktop\dino_spectator.exe COM7
```

Press the button on the ESP32 to start, jump, or restart. The desktop window displays the board's score, difficulty, and game state. You can resize it while watching. On Linux and macOS, pass the serial device path, such as `/dev/ttyUSB0` or `/dev/cu.usbserial-0001`.

### Follow one frame through the code

1. [dino_game.cpp](src/game/dino/dino_game.cpp) captures a `DinoFrame` after the ESP32 updates the game. It copies the dimensions of the world, the player and obstacle rectangles, the score, and the current pose. ESP32 uses a 128 × 64 world. The airborne and game-over poses come from the game state, and the running poses alternate every 120 ms.
2. [spectator_stream.cpp](src/platform/esp32/main/spectator_stream.cpp) hands the frame to a task that writes to the serial console. The queue holds one pending frame. If serial output falls behind, the newest frame replaces the pending one.
3. [frame_protocol.cpp](src/spectator/frame_protocol.cpp) encodes the frame as a `DINO1` line. The fields are width, height, ground Y, score, difficulty, screen, pose, and obstacle count, followed by the Dino rectangle and up to 16 obstacle rectangles. A rectangle contains X, Y, width, and height in hundredths of a world pixel. This preserves fractional and negative coordinates on the wire and keeps the fields readable in a serial terminal.
4. [spectator_main.cpp](src/platform/desktop/spectator_main.cpp) reads the most recent complete frame and uses one uniform scale to fit the scene to the window. It draws the Dino sprite for the received pose, the obstacles, and the HUD. Game simulation and input run on the ESP32.
