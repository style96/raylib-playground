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
cmake --build out/build/x64-debug --target cpp_test collider_test dino_game_test
ctest --test-dir out/build/x64-debug --output-on-failure --no-tests=error
```

## Headless

Build the core libraries without Raylib and run their tests with CTest.

```powershell
cmake --preset x64-debug -B out/build/x64-headless -DPLAYGROUND_BUILD_DESKTOP=OFF -DBUILD_TESTING=ON
cmake --build out/build/x64-headless
ctest --test-dir out/build/x64-headless --output-on-failure --no-tests=error
```
