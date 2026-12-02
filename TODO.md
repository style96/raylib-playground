# Raylib Playground TODO

- [ ] Use SmartSpectra camera tracking in the eight-second difficulty rule. `Poll()` reports blink events. Pass eye-tracking validity from `SmartSpectraSource` to `DinoGame` through `Application`. Reset the timer when face or eye tracking is lost. After tracking resumes, decrease difficulty only after eight uninterrupted seconds with eyes open.


# ESP32 Migration
| Topic | Recommendation |
|:------------------:|:-----------------------------------------------------------------:|
| Alpha mask | Use a packed bitmask. |
| Dynamic allocation | Reduce allocations in the game loop. |
| std::vector | Use `reserve()` where appropriate. |
| Obstacle count | Set an upper limit. |
| PNG files | Evaluate preprocessed sprite data. |
| Color format | Evaluate RGB565. |
| Floating point | Keep floating point initially and optimize based on measurements. |
| Rendering | Evaluate dirty rectangles for partial redraws. |
| Logging | Make logging configurable. |
| Resolution | Support different display sizes independently of the Raylib window. |

Refactoring roadmap

- [ ]  Math Types
Define custom Vec2 and Rect types.
- [ ]  Collision Decoupling
Remove the Obstacle and Raylib dependencies.
- [ ]  Unit Tests
Run collision tests without Raylib.
- [ ]  Renderer Abstraction
Define the IRenderer interface.
- [ ]  Asset Management
Move texture ownership to the platform layer.
- [ ]  Input Abstraction
Separate keyboard, SmartSpectra, and GPIO input implementations.
- [ ]  Game Loop
Separate game updates and rendering from platform lifecycle management.
- [ ]  Build System
Separate core and platform targets.
- [ ]  Headless Test
Build and test the game logic without Raylib.
- [ ]  ESP32 Port
Implement AdafruitRenderer.

# Architecture Example

![Architecture](image.png)

# How to use codex as Tech Lead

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
