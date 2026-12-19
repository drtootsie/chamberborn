# Chamberborn

A 100% gamepad-first, twin-stick bullet-hell roguelite (**Enter the Gungeon × Hades** hybrid) built in **C++20 + SDL2**.

See [DESIGN.md](DESIGN.md) for the full Game Design Document (Aspect Weapons, Found Sidearms, Patron Boons, Duo Synergies, and Controls) and [ROADMAP.md](ROADMAP.md) for AI-DLC Bolt milestones.

## Controls (Gamepad-First, Zero L3/R3)
- **Left Stick / D-Pad**: Move
- **Right Stick**: 360° Aim
- **RT**: Fire
- **LT**: Dodge Roll (i-frames)
- **RB**: Gun-Bash (deflect bullets) / Timed Active Reload
- **LB**: Soul Blank (clear bullets + Patron burst)
- **Y**: Swap Weapon
- **A**: Interact / Select Boon

*(Keyboard + Mouse fallback for desktop testing: `WASD` move, `Mouse` aim, `LMB` fire, `Space` dodge roll, `R`/`RMB` bash & active reload, `Q` soul blank, `E` swap weapon.)*

## Build & Test
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/chamberborn
```
