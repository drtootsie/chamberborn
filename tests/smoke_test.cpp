#include "chamberborn_core.hpp"

#include <cstdio>
#include <cstdlib>

#define REQUIRE(cond)                                                          \
    do {                                                                       \
        if (!(cond)) {                                                         \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            return 1;                                                          \
        }                                                                      \
    } while (0)

using namespace chamberborn;

int main() {
    // 1. Revolver of Ash fires & enters reload after 6 shots
    {
        GameWorld world;
        PlayerInput in{};
        in.aim_x = 1.0f;
        in.aim_y = 0.0f;
        in.fire_held = true;

        for (int i = 0; i < 6; ++i) {
            world.step(0.016f, in);
            // Advance past fire cooldown (0.24s)
            for (int t = 0; t < 16; ++t) {
                PlayerInput idle{};
                world.step(0.016f, idle);
            }
        }
        REQUIRE(world.current_weapon().ammo == 0);
        REQUIRE(world.current_weapon().reloading);
    }

    // 2. Active Reload + Keraunos Capacitor Snap boon triggers chain lightning
    {
        GameWorld world;
        world.grant_boon(PatronId::Keraunos, BoonSlot::ActiveReload);
        auto& w = world.current_weapon();
        w.ammo = 0;
        w.reloading = true;
        w.reload_timer = get_weapon_spec(w.id).reload_time * 0.45f; // ~55% progress (sweet spot)

        PlayerInput in{};
        in.bash_or_reload_pressed = true;
        world.step(0.016f, in);

        REQUIRE(!w.reloading);
        REQUIRE(w.ammo == get_weapon_spec(w.id).mag_size);
        REQUIRE(world.active_reloads == 1);
    }

    // 3. Dodge Roll i-frames & rolling through a bullet refunds 1 shell
    {
        GameWorld world;
        world.current_weapon().ammo = 3;
        // Place an enemy bullet right on the player
        for (auto& b : world.bullets) {
            if (!b.active) {
                b.active = true;
                b.from_player = false;
                b.x = world.player.x;
                b.y = world.player.y;
                b.vx = 0.0f;
                b.vy = 0.0f;
                b.radius = 6.0f;
                b.damage = 15.0f;
                b.life = 2.0f;
                break;
            }
        }
        int hp_before = world.player.hp;
        PlayerInput in{};
        in.dodge_pressed = true;
        world.step(0.016f, in);

        REQUIRE(world.player.hp == hp_before);
        REQUIRE(world.current_weapon().ammo == 4);
    }

    // 4. Soul Blank clears all enemy bullets
    {
        GameWorld world;
        for (int i = 0; i < 4; ++i) {
            world.step(0.5f, PlayerInput{});
        }
        int before = world.active_enemy_bullet_count();
        REQUIRE(before > 0);

        PlayerInput blank{};
        blank.blank_pressed = true;
        world.step(0.016f, blank);
        REQUIRE(world.active_enemy_bullet_count() == 0);
    }

    // 5. Cover Table flipping blocks enemy bullets
    {
        GameWorld world;
        world.player.x = world.tables[0].x;
        world.player.y = world.tables[0].y;
        PlayerInput flip{};
        flip.interact_pressed = true;
        world.step(0.016f, flip);
        REQUIRE(world.flipped_tables == 1);
        REQUIRE(world.tables[0].state == TableState::Flipped);

        // Spawn an enemy bullet hitting the flipped table
        for (auto& b : world.bullets) {
            if (!b.active) {
                b.active = true;
                b.from_player = false;
                b.x = world.tables[0].x;
                b.y = world.tables[0].y;
                b.vx = 0.0f;
                b.vy = 0.0f;
                b.radius = 5.0f;
                b.damage = 20.0f;
                b.life = 2.0f;
                break;
            }
        }
        float hp_before = world.tables[0].hp;
        world.step(0.016f, PlayerInput{});
        REQUIRE(world.tables[0].hp < hp_before);
    }

    // 6. Duo Synergy detection (Keraunos + Miasma = Acid Rain)
    {
        GameWorld world;
        world.grant_boon(PatronId::Keraunos, BoonSlot::ActiveReload);
        world.grant_boon(PatronId::Miasma, BoonSlot::GunBash);
        REQUIRE(world.has_duo_acid_rain());
        REQUIRE(!world.has_duo_molten_mirror());
    }

    std::printf("chamberborn_smoke: all 6 deterministic tests passed.\n");
    return 0;
}
