# raylib-playground

Komutları **Developer PowerShell for Visual Studio** içinde, x64 ortamında ve depo kökünde çalıştır. CMake, Ninja ve MSVC gerekli.

## Oyun

### CMake yapılandırması, tam derleme ve EXE

```powershell
cmake --preset x64-debug -DPLAYGROUND_BUILD_DESKTOP=ON -DBUILD_TESTING=ON
cmake --build out/build/x64-debug
.\out\build\x64-debug\raylib_playground.exe
```

### Yalnızca oyun hedefi

```powershell
cmake --build out/build/x64-debug --target raylib_playground
```

## Testler

```powershell
cmake --build out/build/x64-debug --target cpp_test collider_test dino_game_test
ctest --test-dir out/build/x64-debug --output-on-failure --no-tests=error
```

## Headless

Çekirdek kütüphaneleri Raylib olmadan derlenir. CTest, bu kütüphaneleri kullanan testleri çalıştırır.

```powershell
cmake --preset x64-debug -B out/build/x64-headless -DPLAYGROUND_BUILD_DESKTOP=OFF -DBUILD_TESTING=ON
cmake --build out/build/x64-headless
ctest --test-dir out/build/x64-headless --output-on-failure --no-tests=error
```
