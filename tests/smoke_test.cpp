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

    // 6. Duo Synergy detection (all 6 Duos)
    {
        GameWorld world;
        world.grant_boon(PatronId::Keraunos, BoonSlot::ActiveReload);
        world.grant_boon(PatronId::Miasma, BoonSlot::GunBash);
        REQUIRE(world.has_duo_acid_rain());
        REQUIRE(!world.has_duo_molten_mirror());

        world.grant_boon(PatronId::Pyre, BoonSlot::DodgeRoll);
        REQUIRE(world.has_duo_iron_tempest());

        world.grant_boon(PatronId::Kronik, BoonSlot::SoulBlank);
        REQUIRE(world.has_duo_chrono_forge());
        REQUIRE(world.has_duo_overclocked());
    }

    // 7. New Sidearms (RicochetSaw bounces, AnvilCannon AoE, MirrorLock twin-shot)
    {
        GameWorld world;
        world.reset(WeaponId::RicochetSaw, WeaponId::AnvilCannon, 0);
        PlayerInput fire{};
        fire.fire_held = true;
        fire.aim_x = 1.0f;
        fire.aim_y = 0.0f;
        world.step(0.016f, fire);
        bool found_saw = false;
        for (const auto& b : world.bullets) {
            if (b.active && b.from_player && b.bounces_left == 4) found_saw = true;
        }
        REQUIRE(found_saw);

        PlayerInput swap{};
        swap.swap_pressed = true;
        world.step(0.016f, swap);
        world.step(0.016f, fire);
        bool found_anvil = false;
        for (const auto& b : world.bullets) {
            if (b.active && b.from_player && b.explosive) found_anvil = true;
        }
        REQUIRE(found_anvil);
    }

    // 8. Destructible Brass Urns grant casings
    {
        GameWorld world;
        REQUIRE(world.urns[0].active);
        world.player.x = world.urns[0].x - 24.0f;
        world.player.y = world.urns[0].y;
        PlayerInput bash{};
        bash.aim_x = 1.0f;
        bash.aim_y = 0.0f;
        bash.bash_or_reload_pressed = true;
        world.step(0.016f, bash);
        REQUIRE(!world.urns[0].active);
        REQUIRE(world.urns_broken >= 1);
        REQUIRE(world.casings_earned >= 3);
    }

    // 9. Biome 2 Gunpowder Foundry, Boss 2, and Heat scaling
    {
        GameWorld world;
        world.reset(WeaponId::RevolverOfAsh, WeaponId::MirrorLock, 2);
        REQUIRE(world.current_biome() == BiomeId::BrassCatacombs);
        world.jump_to_room(10);
        REQUIRE(world.current_biome() == BiomeId::GunpowderFoundry);
        REQUIRE(world.active_enemy_count() == 1);
        REQUIRE(world.enemies[0].kind == EnemyKind::FurnaceWardenBoss);
        REQUIRE(world.enemies[0].max_hp > 920.0f); // Heat 2 (+24%)
    }

    // 10. MetaSaveData serialize/deserialize round-trip
    {
        MetaSaveData s;
        s.brass_casings = 145;
        s.heat_level = 3;
        s.best_room = 10;
        s.total_kills = 88;
        s.total_runs = 7;
        s.victories = 2;
        std::string txt = serialize_save(s);

        MetaSaveData loaded;
        REQUIRE(deserialize_save(txt, loaded));
        REQUIRE(loaded.brass_casings == 145);
        REQUIRE(loaded.heat_level == 3);
        REQUIRE(loaded.best_room == 10);
        REQUIRE(loaded.total_kills == 88);
        REQUIRE(loaded.total_runs == 7);
        REQUIRE(loaded.victories == 2);
    }

    // 11. Biome 3 Clockwork Vault, Boss 3, and ShrineShop transition
    {
        GameWorld world;
        world.jump_to_room(15);
        REQUIRE(world.current_biome() == BiomeId::ClockworkVault);
        REQUIRE(world.active_enemy_count() == 1);
        REQUIRE(world.enemies[0].kind == EnemyKind::ChronosAutomatonBoss);

        world.jump_to_room(5);
        world.casings_earned = 20;
        world.enemies[0].active = false;
        world.step(0.016f, PlayerInput{});
        REQUIRE(world.phase == RunPhase::ShrineShop);
        world.choose_shrine_option(0); // Repair Plating (-15 casings)
        REQUIRE(world.casings_earned == 5);
        world.choose_shrine_option(2); // Claim Boon & advance to Room 6
        REQUIRE(world.phase == RunPhase::Combat);
        REQUIRE(world.room_index == 6);
        REQUIRE(world.current_biome() == BiomeId::GunpowderFoundry);
    }

    // 12. Casing Foundry Hub upgrades + MetaSaveData persistence
    {
        MetaSaveData meta;
        meta.brass_casings = 120;
        REQUIRE(buy_foundry_upgrade(meta, 0)); // Vitality (-25)
        REQUIRE(buy_foundry_upgrade(meta, 1)); // Armor (-40)
        REQUIRE(buy_foundry_upgrade(meta, 2)); // Blanks (-35)
        REQUIRE(meta.brass_casings == 20);
        REQUIRE(meta.vitality_rank == 1);
        REQUIRE(meta.armor_rank == 1);
        REQUIRE(meta.blank_rank == 1);

        MetaSaveData loaded;
        REQUIRE(deserialize_save(serialize_save(meta), loaded));
        REQUIRE(loaded.vitality_rank == 1);
        REQUIRE(loaded.armor_rank == 1);
        REQUIRE(loaded.blank_rank == 1);

        GameWorld world;
        world.apply_meta_upgrades(loaded);
        REQUIRE(world.player.max_hp == 115);
        REQUIRE(world.player.armor == 2);
        REQUIRE(world.player.blanks == 3);
    }

    // 13. Weapon Aspect unlock, save round-trip, and Awakened BeeHive mag boost
    {
        MetaSaveData meta;
        meta.brass_casings = 50;
        REQUIRE(buy_or_toggle_aspect(meta, WeaponId::TheBeeHive));
        REQUIRE(meta.brass_casings == 20);
        REQUIRE(is_aspect_unlocked(meta, WeaponId::TheBeeHive));
        REQUIRE(is_aspect_selected(meta, WeaponId::TheBeeHive));

        MetaSaveData loaded;
        REQUIRE(deserialize_save(serialize_save(meta), loaded));
        REQUIRE(is_aspect_unlocked(loaded, WeaponId::TheBeeHive));
        REQUIRE(is_aspect_selected(loaded, WeaponId::TheBeeHive));

        GameWorld world;
        world.reset(WeaponId::TheBeeHive, WeaponId::RevolverOfAsh, 0);
        world.apply_meta_upgrades(loaded);
        REQUIRE(world.player.slots[0].aspect == AspectId::Awakened);
        REQUIRE(GameWorld::effective_mag_size(world.player.slots[0]) == 10);
        REQUIRE(world.player.slots[0].ammo == 10);
    }

    // 14. Endless Chaos Spire (Rooms 16+) scaling & cycling boss
    {
        GameWorld world;
        world.enter_endless_spire();
        REQUIRE(world.endless_mode);
        REQUIRE(world.room_index == 16);
        REQUIRE(world.phase == RunPhase::Combat);
        REQUIRE(world.current_biome() == BiomeId::BrassCatacombs);

        world.jump_to_room(20);
        bool found_boss = false;
        for (const auto& e : world.enemies) {
            if (e.active && (e.kind == EnemyKind::GrandCaliberBoss ||
                             e.kind == EnemyKind::FurnaceWardenBoss ||
                             e.kind == EnemyKind::ChronosAutomatonBoss)) {
                found_boss = true;
                break;
            }
        }
        REQUIRE(found_boss);
    }

    // 15. Awakened RevolverOfAsh ignites enemies & deals boosted damage
    {
        GameWorld world;
        world.reset(WeaponId::RevolverOfAsh, WeaponId::TheBeeHive, 0);
        world.player.slots[0].aspect = AspectId::Awakened;
        for (auto& e : world.enemies) e.active = false;
        world.enemies[0].active = true;
        world.enemies[0].kind = EnemyKind::ShellKin;
        world.enemies[0].x = world.player.x + 80.0f;
        world.enemies[0].y = world.player.y;
        world.enemies[0].hp = 100.0f;
        world.enemies[0].max_hp = 100.0f;
        world.enemies[0].radius = 18.0f;

        PlayerInput in{};
        in.aim_x = 1.0f;
        in.aim_y = 0.0f;
        in.fire_held = true;
        world.step(0.016f, in);
        in.fire_held = false;
        for (int i = 0; i < 20; ++i) world.step(0.016f, in);
        REQUIRE(world.enemies[0].hp < 75.0f);
        REQUIRE(world.enemies[0].burn_timer > 0.0f);
    }

    // 16. Keepsake save round-trip, apply_meta_upgrades, and AegisShard / CharredCoin effects
    {
        MetaSaveData meta;
        meta.equipped_keepsake = static_cast<int>(KeepsakeId::AegisShard);
        MetaSaveData loaded;
        REQUIRE(deserialize_save(serialize_save(meta), loaded));
        REQUIRE(loaded.equipped_keepsake == static_cast<int>(KeepsakeId::AegisShard));

        GameWorld world;
        world.reset(WeaponId::RevolverOfAsh, WeaponId::TheBeeHive, 0);
        world.apply_meta_upgrades(loaded);
        REQUIRE(world.player.keepsake == KeepsakeId::AegisShard);
        REQUIRE(world.player.armor == 2); // 1 base + 1 AegisShard
    }

    // 17. Elite enemy kill awards +4 bonus casings and records post-run telemetry
    {
        GameWorld world;
        world.reset(WeaponId::RevolverOfAsh, WeaponId::TheBeeHive, 0);
        for (auto& e : world.enemies) e.active = false;
        world.enemies[0].active = true;
        world.enemies[0].kind = EnemyKind::ShellKin;
        world.enemies[0].is_elite = true;
        world.enemies[0].x = world.player.x + 80.0f;
        world.enemies[0].y = world.player.y;
        world.enemies[0].hp = 20.0f;
        world.enemies[0].max_hp = 20.0f;
        world.enemies[0].radius = 18.0f;

        PlayerInput in{};
        in.aim_x = 1.0f;
        in.aim_y = 0.0f;
        in.fire_held = true;
        for (int i = 0; i < 15 && world.enemies[0].active; ++i) {
            world.step(0.016f, in);
        }
        REQUIRE(!world.enemies[0].active);
        REQUIRE(world.kills == 1);
        REQUIRE(world.elites_slain == 1);
        REQUIRE(world.casings_earned == 6); // 2 base + 4 elite bonus
        REQUIRE(world.damage_dealt >= 19.9f);
        REQUIRE(world.run_time_sec > 0.0f);
    }

    // 18. Settings persistence, screen-shake toggle, and aim-assist toggle
    {
        MetaSaveData save;
        save.sfx_volume = 50;
        save.bgm_volume = 30;
        save.screen_shake = false;
        save.aim_assist = false;
        save.fullscreen = true;
        std::string txt = serialize_save(save);
        MetaSaveData loaded;
        REQUIRE(deserialize_save(txt, loaded));
        REQUIRE(loaded.sfx_volume == 50);
        REQUIRE(loaded.bgm_volume == 30);
        REQUIRE(!loaded.screen_shake);
        REQUIRE(!loaded.aim_assist);
        REQUIRE(loaded.fullscreen);

        GameWorld world;
        world.reset(WeaponId::RevolverOfAsh, WeaponId::TheBeeHive, 0);
        world.apply_meta_upgrades(loaded);
        PlayerInput in{};
        in.blank_pressed = true;
        world.step(0.016f, in);
        REQUIRE(world.shake_timer == 0.0f);
    }

    // 19. Hit-stop freeze on blank & hit-flash on enemy damage
    {
        GameWorld world;
        world.reset(WeaponId::RevolverOfAsh, WeaponId::TheBeeHive, 0);
        for (auto& e : world.enemies) e.active = false;
        world.enemies[0].active = true;
        world.enemies[0].kind = EnemyKind::ShellKin;
        world.enemies[0].is_elite = true;
        world.enemies[0].x = world.player.x + 70.0f;
        world.enemies[0].y = world.player.y;
        world.enemies[0].hp = 100.0f;
        world.enemies[0].max_hp = 100.0f;
        world.enemies[0].radius = 18.0f;

        PlayerInput in{};
        in.blank_pressed = true;
        world.step(0.016f, in);
        REQUIRE(world.hit_stop_timer > 0.0f);

        // Fire at enemy to trigger hit_flash
        world.hit_stop_timer = 0.0f;
        in = PlayerInput{};
        in.aim_x = 1.0f;
        in.aim_y = 0.0f;
        in.fire_held = true;
        for (int i = 0; i < 12 && world.enemies[0].hit_flash <= 0.0f; ++i) {
            world.step(0.016f, in);
        }
        REQUIRE(world.enemies[0].hit_flash > 0.0f);
    }

    // 20. All 6 Duo Synergies & Biome 2 Foundry / Biome 3 Vault verification
    {
        GameWorld world;
        world.reset(WeaponId::RevolverOfAsh, WeaponId::TheBeeHive, 0);
        world.player.boons[static_cast<size_t>(BoonSlot::DodgeRoll)] = PatronId::Miasma;
        world.player.boons[static_cast<size_t>(BoonSlot::ActiveReload)] = PatronId::Keraunos;
        world.player.boons[static_cast<size_t>(BoonSlot::GunBash)] = PatronId::Aegis9;
        world.player.boons[static_cast<size_t>(BoonSlot::SoulBlank)] = PatronId::Pyre;
        REQUIRE(world.has_duo_acid_rain());
        REQUIRE(world.has_duo_molten_mirror());
        REQUIRE(world.has_duo_volt_venom());
        REQUIRE(world.has_duo_iron_tempest());

        world.player.boons[static_cast<size_t>(BoonSlot::GunBash)] = PatronId::Kronik;
        REQUIRE(world.has_duo_overclocked());
        REQUIRE(world.has_duo_chrono_forge());

        world.room_index = 6;
        REQUIRE(world.current_biome() == BiomeId::GunpowderFoundry);
        world.room_index = 11;
        REQUIRE(world.current_biome() == BiomeId::ClockworkVault);
    }

    std::printf("chamberborn_smoke: all 20 deterministic tests passed.\n");
    return 0;
}
