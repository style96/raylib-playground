# Raylib Playground TODO

## Implemented

- [x] Use platform-independent `Vec2` and `Rect` types in the game core.
- [x] Decouple collision detection from Raylib and game entity classes.
- [x] Keep desktop texture ownership in the desktop platform layer.
- [x] Separate the desktop application, headless test targets, and ESP-IDF project.
- [x] Wire the shared `DinoGame` into the ESP32 OLED prototype with GPIO input and platform-specific obstacle settings.

## Verification

- [ ] Follow the [README](README.md) from a clean build directory. Launch the Windows desktop executable and run all eight headless CTest cases.
- [ ] Build and flash the firmware. Verify start, jump, collision, and restart on the ESP32 OLED.
- [ ] Update the Dino bounds test diagnostic to report the expected starting X of `80`.

## ESP32 prototype

- [ ] Measure the game update, OLED framebuffer drawing, and I²C transfer separately. Use the results to set the game update and display refresh rates.
- [ ] Tune jump height and timing for the 128 × 64 playfield.
- [ ] Add an OLED HUD and a dedicated Game Over screen. Decide whether to use the second GPIO button.
- [ ] Evaluate partial OLED redraws if full-frame I²C transfers limit responsiveness. Evaluate allocation limits, preprocessed assets, and numeric changes only where measurements justify them. Revisit RGB565 for a future color display.
- [ ] Revisit packed collision masks as a low-priority optimization after profiling the active collider on ESP32.

## Shared game and input

- [ ] Pass eye-tracking validity from `SmartSpectraSource` through `Application` to `DinoGame`. Reset the eight-second difficulty timer when face or eye tracking is lost and decrease difficulty only after eight uninterrupted seconds of valid eyes-open tracking.
- [ ] Review the desktop and ESP32 input mappings and renderer responsibilities once both platform loops are stable. Introduce a shared interface if both implementations need the same contract.

## How to use Codex as tech lead

- Overall progress review

Review my latest changes against the refactoring roadmap. Do not modify any files.



- Review recent changes

Review my uncommitted changes. Identify architectural issues, potential regressions, and unnecessary dependencies.



- Next development task

Based on the current roadmap status, recommend my next refactoring task. Explain the reasoning without implementing it.



- Dependency analysis

Perform a read-only dependency analysis. Identify direct and transitive Raylib dependencies in the game core.



- Embedded compatibility review

Review the current implementation from an embedded systems perspective, specifically for future ESP32 portability.



- Architectural decision review

Challenge my latest architectural decisions. Compare alternative approaches and explain their trade-offs.



- Phase completion review

Verify whether the current roadmap phase is actually completed. Identify missing requirements and acceptance criteria.
