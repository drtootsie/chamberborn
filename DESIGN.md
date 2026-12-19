# CHAMBERBORN — Game Design Document

> **High Concept:** *Enter the Gungeon* meets *Hades*. A 100% gamepad-first twin-stick bullet-hell roguelite set inside **The Armory of the Dead**—a sentient clockwork underworld where fallen Gods of War, Thunder, Plague, Ash, and Time bless your chambers with **Caliber Boons**.

---

## 1. Core Pillars
1. **Twin-Stick Gunplay × Dash-Weave Momentum:** *Gungeon*'s tactical positioning, active reloads, and dodge-roll i-frames fused with *Hades*'s aggressive dash-strikes and room-clear flow.
2. **Verb-Mutating Boons (No Boring "+10% Stat" Filler):** Patron Boons attach directly to your **Dodge-Roll**, **Active Reload**, **Gun-Bash**, **Last-Shot**, and **Soul Blank**.
3. **2-Slot Loadout Synergy:** Carry 1 permanent **Aspect Weapon** (selected in *The Casing Foundry* hub) + 1 **Gungeon Sidearm** found mid-run. Pairings unlock **Duo Mutations**.
4. **100% Gamepad-First:** Designed for Xbox One Dev Mode, TrimUI Smart Pro (PortMaster `aarch64`), and laptop controllers. **Zero L3/R3 or mouse/keyboard-only mechanics.**

---

## 2. Gamepad Control Scheme (`SDL_GameController`)
| Input | Action | Notes |
| :--- | :--- | :--- |
| **Left Stick / D-Pad** | Move | 8-way / analog velocity |
| **Right Stick** | 360° Aim | Subtle controller bullet-magnetism |
| **RT (Right Trigger)** | Fire | Hold for auto/charge weapons |
| **LT (Left Trigger)** | Dodge Roll | i-frames over low bullets; reloads 1 shell if rolling through a bullet |
| **RB (Right Bumper)** | Gun-Bash / Active Reload | Melee deflect arc when mag > 0; timed **Active Reload** when reloading |
| **LB (Left Bumper)** | Soul Blank | Clears all enemy bullets on screen + fires Patron counter-burst |
| **Y** | Swap Weapon | Toggles between Aspect Weapon and Found Sidearm |
| **A** | Interact / Flip Cover | Flip tables for temporary bullet-shielding; pick up Boons/Sidearms |
| **Start** | Pause / Pact Menu | Inspect active Boons & Duo Synergies |

---

## 3. Arsenal: Aspect Weapons & Found Sidearms

### Permanent Aspect Weapons (Hub-Unlocked)
| Weapon | Archetype | Mag / Fire Rate | Signature Mechanic |
| :--- | :--- | :--- | :--- |
| **Revolver of Ash** | 6-Shooter | 6 / Medium | Last round in the cylinder deals **2.5x** crit damage & ignites. |
| **Scatter-Pike** | Breach Shotgun | 4 / Slow | Fires a wide 7-pellet cone; Gun-Bash (`RB`) fires a free point-blank blast. |
| **Chrono-Carbine** | Burst Rifle | 24 / Fast | 3-round bursts; Active Reload (`RB`) slows nearby enemy bullets for 1.5s. |
| **Rail-Harpoon** | Piercing Lance | 2 / Charge | Pierces all enemies & pins them to walls; tether pulls you toward pinned foes. |
| **Censer-Flail** | Twin-Orb Launcher | 8 / Medium | Fires orbiting brass censers that boomerang back to your position on reload. |
| **Vesper-SMG** | Twin-Barrel | 36 / Very Fast | Accuracy tightens as you hold fire; Dodge-Rolling vents heat as a fire ring. |

### Found Gungeon Sidearms (Mid-Run Drops)
| Sidearm | Vibe | Weird Gungeon Twist |
| :--- | :--- | :--- |
| **The Bee-Hive** | Swarm Launcher | Fires angry clockwork bees that lock onto enemies after bouncing once. |
| **Ricochet Saw** | Sawblade Gun | Blades bounce up to 4 times off walls, gaining +25% damage per bounce. |
| **Anvil Cannon** | Heavy Mortar | Drops a literal iron anvil from above; crushes shields and flips nearby tables. |
| **Mirror-Lock** | Laser Prism | Splits into 3 beams whenever it passes through an enemy bullet. |
| **Coin-Flinger** | Greed Pistol | Uses 1 Brass Obol per shot for guaranteed crits; refunds 2 Obols on kill. |
| **Frost-Bellows** | Cryo Cone | Freezes enemy bullets mid-air into shatterable ice shards. |

---

## 4. The Pantheon: Patron Boons & Duo Synergies

### Patrons (4 Core Boon Slots Each)
| Patron | Domain | Dodge-Roll Boon (`LT`) | Active Reload Boon (`RB`) | Gun-Bash Boon (`RB`) | Soul Blank Boon (`LB`) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Keraunos** | Thunder | **Volt Step:** Rolling leaves an arcing lightning trail. | **Capacitor Snap:** Timed reload fires chain-lightning at 3 foes. | **Thunderclap:** Bash emits a shockwave that stuns elites. | **Skyfall:** Blank calls 5 lightning bolts onto highest-HP targets. |
| **Aegis-9** | Iron & Deflect | **Mirror Roll:** Rolling through bullets reflects them at 150% speed. | **Fortress Mag:** Timed reload grants 1 temporary Armor Plate. | **Parry Arc:** Bash reflects enemy projectiles in a 120° cone. | **Bastion Pulse:** Blank converts cleared bullets into homing iron darts. |
| **Miasma** | Plague | **Spore Wake:** Rolling drops toxic clouds that slow & poison. | **Blight Eject:** Empty-clip reload explodes the spent mag in acid. | **Venom Fang:** Bash applies 3 stacks of Rupture (detonates on death). | **Pandemic:** Blank spreads all active poison stacks to every enemy. |
| **Pyre** | Forge-Fire | **Cinder Dash:** Rolling leaves burning slag pools. | **Tracer Rounds:** Timed reload superheats the next magazine (+40% burn). | **Slag Cleave:** Bash launches a wide wave of molten sparks. | **Supernova:** Blank ignites the entire room & melts enemy shields. |
| **Kronik** | Clockwork Time | **Phase Shift:** Extended i-frames; leaves a decoy that draws fire. | **Rewind Clip:** Timed reload has a 50% chance to not consume reserve ammo. | **Stasis Strike:** Bash freezes struck enemies in time for 2.0s. | **Time Stop:** Blank freezes all enemies & bullets for 3.0s before clearing. |

### Sample Duo Synergies (2 Patrons Combined)
* **Keraunos + Miasma (*Acid Rain*):** Poisoned enemies struck by chain lightning detonate in a corrosive storm.
* **Aegis-9 + Pyre (*Molten Mirror*):** Reflected bullets ignite and leave burning trails on impact.
* **Kronik + Keraunos (*Overclocked*):** Stasis-frozen enemies take rapid tick damage from arcing static.
* **Pyre + Miasma (*Detonation*):** Igniting a poisoned enemy triggers an instant **Blast** explosion.

---

## 5. Biome 1: The Brass Catacombs (Vertical Slice)
* **Palette & Feel:** Warm oxidized brass, obsidian tiles, glowing amber/cyan bullet telegraphs.
* **Enemies:**
  1. **Shell-Kin:** Classic walking cartridge firing single aimed rounds.
  2. **Shotgun-Deacon:** Slow armored sentinel firing 5-way spreads.
  3. **Bouncer-Cog:** Rolling clockwork gear that ricochets off walls and fires 4-way cross bursts.
  4. **Sniper-Lantern:** Projects a crimson laser sight for 1.2s before firing a high-velocity rail shot.
* **Boss — *The Grand Caliber (Clockwork Archon)*:**
  * *Phase 1:* Rotating bullet-spiral + sweeping laser sight + summons 2 Shell-Kin.
  * *Phase 2 (<50% HP):* Arena floor grates ignite; fires alternating ring bursts that reward Dodge-Rolling *into* the pattern + Gun-Bashing reflected shots back.

---

## 6. Technical Architecture (C++20 / SDL2)
* **Headless Core (`src/chamberborn_core.hpp`):** Pure C++20 simulation (player state, twin-stick aiming, dodge-roll i-frames, active reload timing window, bullet ring-buffer pool, enemy AI, room-graph generator, Patron Boons). Zero SDL2 dependency so `tests/smoke_test.cpp` runs fast in `CTest`.
* **SDL2 Renderer & Input (`src/main.cpp`):** `SDL_GameController` twin-stick input + crisp 2D orthographic primitive/particle rendering + compact 5x7 bitmap HUD (no `SDL_ttf` dependency, clean Xbox UWP & PortMaster compatibility).
* **Cross-Platform CI:** Linux x64, Linux `aarch64` (`ubuntu-24.04-arm`), Windows x64, and Xbox One Dev Mode UWP (`.appx` via `vcpkg` `x64-uwp`).
