# raylib-playground

Run the commands from the repository root in an x64 **Developer PowerShell for Visual Studio**. CMake, Ninja, and MSVC are required.

## Game

### Configure, build, and run

```powershell
cmake --preset x64-debug -DPLAYGROUND_BUILD_DESKTOP=ON -DBUILD_TESTING=ON
cmake --build out/build/x64-debug
.\out\build\x64-debug\raylib_playground.exe
```

### Build only the game target

```powershell
cmake --build out/build/x64-debug --target raylib_playground
```

## Tests

```powershell
cmake --build out/build/x64-debug --target cpp_test collider_test dino_game_test game_link_test
ctest --test-dir out/build/x64-debug --output-on-failure --no-tests=error
```

## Headless

Build the core libraries without Raylib and run their tests with CTest.

```powershell
cmake --preset x64-debug -B out/build/x64-headless -DPLAYGROUND_BUILD_DESKTOP=OFF -DBUILD_TESTING=ON
cmake --build out/build/x64-headless
ctest --test-dir out/build/x64-headless --output-on-failure --no-tests=error
```

## ESP32 live gameplay

The ESP32 runs the same Dino game core as the local desktop game. The desktop
reuses the existing Raylib renderer and sends button presses to the board.
This example targets a classic ESP32 DevKit with a USB-to-UART bridge connected
to UART0 (TX GPIO1, RX GPIO3).

### Flash the board

Use an ESP-IDF 5.4 or newer shell. Substitute your serial port in the flash
command (for example `COM3` on Windows).

```sh
cd firmware
idf.py set-target esp32
idf.py -p /dev/ttyUSB0 flash
cd ..
```

### Run the desktop client

Install the libserialport development headers and library (Ubuntu/Debian:
`libserialport-dev`, Windows with vcpkg: `vcpkg install libserialport:x64-windows`).
For vcpkg, pass its CMake toolchain at configure time. Use the same architecture
for vcpkg and your C++ build. If installed outside the default CMake search
paths, pass `SERIALPORT_INCLUDE_DIR` and `SERIALPORT_LIBRARY` explicitly.

```sh
cmake -S . -B out/esp32-desktop -DPLAYGROUND_ENABLE_ESP32_LINK=ON
cmake --build out/esp32-desktop
./out/esp32-desktop/raylib_playground --esp32 /dev/ttyUSB0
```

On Windows use the `x64-debug` preset with
`-DPLAYGROUND_ENABLE_ESP32_LINK=ON`, then pass `--esp32 COM3` to the executable
in the preset's build directory. Close any serial monitor before opening the
desktop client. Run the executable without arguments for local gameplay.

| Action | Keyboard | Gamepad |
|---|---|---|
| Start / restart | Enter | Start |
| Jump | Up | Bottom face button |
| Fast fall | Down | D-pad Down |
| Blink | Space | |

When the desktop first receives a scene, press Enter to start, then Up to
jump. Unplug the board to see the connection status and reconnect it on the
same port to resume receiving scenes.

### Serial messages

The link runs at 460800 baud, 8N1. Each message is one newline-terminated
ASCII line. Coordinates use the desktop game's 1280 × 720 logical canvas.

- Desktop → ESP32: `I1 <actions>`. Add bit values 1 (start), 2 (jump),
  4 (fast fall), 8 (blink). The ESP32 consumes button presses once at 60 Hz.
- ESP32 → desktop: `S1 <screen> <difficulty> <score> <obstacle-count>
  <dino-x> <dino-y> <dino-width> <dino-height> [<obstacle-x> <obstacle-y>
  <obstacle-width> <obstacle-height> ...]`. Screen values are 0 (menu),
  1 (playing), and 2 (game over). The board sends complete scenes at 30 Hz.
