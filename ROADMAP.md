# Chamberborn — AI-DLC Roadmap

## Bolt 1: Vertical Slice (Core Twin-Stick + Boons + Biome 1)
- [x] `DESIGN.md` — Full GDD, Patron Boon tables, Aspect Weapons, Controls
- [ ] **U1 — Core Simulation & Combat Loop (`chamberborn_core.hpp`)**:
  - Twin-stick movement & 360° aiming with subtle aim-assist
  - 2-slot weapon system (*Revolver of Ash* + *Scatter-Pike* + *The Bee-Hive* sidearm)
  - Dodge-Roll (`LT`) with i-frames + bullet-through-roll shell refund
  - Gun-Bash (`RB`) melee bullet-deflect + Active Reload timing window
  - Soul Blank (`LB`) screen-clear + counter-burst
  - 3 Patrons (*Keraunos*, *Aegis-9*, *Pyre*) with 9 Boons
- [ ] **U2 — Room Graph, Biome 1 Enemies & Boss**:
  - Procedural 6-room Brass Catacombs floor (Start -> 3 Combat -> Boon Shrine -> Boss)
  - 4 Enemy archetypes (*Shell-Kin*, *Shotgun-Deacon*, *Bouncer-Cog*, *Sniper-Lantern*)
  - Boss: *The Grand Caliber* (2-phase bullet-hell encounter)
- [ ] **U3 — SDL2 Renderer, Gamepad HUD & Hub**:
  - `SDL_GameController` twin-stick mapping (zero L3/R3)
  - 5x7 bitmap HUD (HP, Armor, Soul Blanks, Active Reload bar, Boon badges)
  - Casing Foundry Hub (Aspect Weapon select + Pact of Caliber heat toggle)

## Bolt 2: Duo Synergies, Sidearms & Audio Polish
- [ ] Add *Miasma* & *Kronik* Patrons + 6 Duo Synergies
- [ ] Add *Ricochet Saw*, *Anvil Cannon*, *Mirror-Lock* sidearms
- [ ] Procedural SDL2 audio synthesizer (gunshots, active reload chime, blank boom)
- [ ] Flippable cover tables & destructible brass urns

## Bolt 3: Biome 2 (*The Gunpowder Foundry*) & Meta-Progression
- [ ] Persistent JSON save for Casing Foundry unlocks & Pact of Caliber heat levels
- [ ] Biome 2 enemies, traps, and Boss #2
