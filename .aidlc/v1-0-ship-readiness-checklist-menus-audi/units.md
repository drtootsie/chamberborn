# AI-DLC Units: v1.0 Ship Readiness Checklist (Menus, Audio, Content, Playtest, Packaging)

> Human approval required before running Construction bolts.

| Unit ID | Title | Mode | Target Files | Verification Command | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `U1` | Title Screen & Settings Menu (Gamepad-First UX) | `A` | `src/chamberborn_core.hpp`, `src/main.cpp`, `tests/smoke_test.cpp` | `cmake -B build && cmake --build build -j2 && ctest --test-dir build --output-on-failure` | `DONE` |
| `U2` | Procedural BGM Loop, Hit-Stop & Combat VFX | `A` | `src/chamberborn_core.hpp`, `src/main.cpp`, `tests/smoke_test.cpp` | `cmake -B build && cmake --build build -j2 && ctest --test-dir build --output-on-failure` | `DONE` |
| `U3` | Duo Synergies & Biome 2 Foundry Polish | `A` | `src/chamberborn_core.hpp`, `tests/smoke_test.cpp` | `cmake -B build && cmake --build build -j2 && ctest --test-dir build --output-on-failure` | `DONE` |
| `U4` | Release Packaging (UWP 1.0.0.0 & PortMaster) | `A` | `uwp/Package.appxmanifest`, `portmaster/`, `.github/workflows/build.yml` | `cmake -B build && cmake --build build -j2 && ctest --test-dir build --output-on-failure` | `DONE` |

## Acceptance Criteria
- **U1–U4**: Each unit passes `cmake -B build && cmake --build build -j2 && ctest --test-dir build --output-on-failure` on its `aidlc/v1-0-ship-readiness-checklist-menus-audi-<unit>` branch with 100% gamepad-first controls (zero L3/R3) and no unintended file modifications.
- **Gate 4 (Manual)**: On-device playtest on Xbox One Dev Mode and TrimUI Smart Pro (720p) after U1–U4 merge.
