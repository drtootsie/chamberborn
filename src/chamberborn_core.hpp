#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <sstream>
#include <string>

namespace chamberborn {

constexpr float kArenaWidth = 960.0f;
constexpr float kArenaHeight = 560.0f;
constexpr float kWallMargin = 40.0f;
constexpr float kPi = 3.14159265358979323846f;

enum class WeaponId : uint8_t {
    RevolverOfAsh = 0,
    ScatterPike,
    TheBeeHive,
    RicochetSaw,
    AnvilCannon,
    MirrorLock,
    Count
};

enum class PatronId : uint8_t {
    None = 0,
    Keraunos, // Thunder: chain lightning
    Aegis9,   // Iron: deflect & armor
    Pyre,     // Forge-Fire: burn & slag pools
    Miasma,   // Plague: poison & acid eject
    Kronik    // Time: stasis & slow
};

enum class BoonSlot : uint8_t {
    DodgeRoll = 0,
    ActiveReload,
    GunBash,
    SoulBlank
};

struct Boon {
    PatronId patron = PatronId::None;
    BoonSlot slot = BoonSlot::DodgeRoll;
    const char* name = "";
    const char* desc = "";
};

constexpr std::array<Boon, 12> kBoonPool{{
    {PatronId::Keraunos, BoonSlot::ActiveReload, "CAPACITOR SNAP", "ACTIVE RELOAD FIRES CHAIN LIGHTNING"},
    {PatronId::Keraunos, BoonSlot::SoulBlank, "SKYFALL", "BLANK CALLS LIGHTNING ON TOP FOES"},
    {PatronId::Keraunos, BoonSlot::DodgeRoll, "VOLT STEP", "ROLLING ZAPS NEARBY FOES"},
    {PatronId::Aegis9, BoonSlot::DodgeRoll, "MIRROR ROLL", "ROLL THROUGH BULLETS TO REFLECT 150 PCT"},
    {PatronId::Aegis9, BoonSlot::ActiveReload, "FORTRESS MAG", "ACTIVE RELOAD GRANTS +1 ARMOR"},
    {PatronId::Aegis9, BoonSlot::SoulBlank, "BASTION PULSE", "BLANK TURNS BULLETS INTO HOMING DARTS"},
    {PatronId::Pyre, BoonSlot::DodgeRoll, "CINDER DASH", "ROLLING LEAVES BURNING SLAG POOLS"},
    {PatronId::Pyre, BoonSlot::ActiveReload, "TRACER ROUNDS", "SHOTS IGNITE FOES FOR BURN DMG"},
    {PatronId::Pyre, BoonSlot::SoulBlank, "SUPERNOVA", "BLANK IGNITES ALL FOES IN ROOM"},
    {PatronId::Miasma, BoonSlot::GunBash, "VENOM FANG", "GUN-BASH POISONS FOES FOR HEAVY DOT"},
    {PatronId::Miasma, BoonSlot::SoulBlank, "PANDEMIC", "BLANK SPREADS PLAGUE TO ALL FOES"},
    {PatronId::Kronik, BoonSlot::GunBash, "STASIS STRIKE", "GUN-BASH FREEZES FOES FOR 2.5S"},
}};

struct WeaponSpec {
    WeaponId id;
    const char* name;
    int mag_size;
    float fire_cooldown;
    float reload_time;
    float projectile_speed;
    float base_damage;
    int pellets;
    float spread_rad;
    bool homing;
    int bounces;
    bool explosive;
    float bullet_radius;
};

constexpr WeaponSpec kWeapons[] = {
    {WeaponId::RevolverOfAsh, "REVOLVER OF ASH", 6, 0.24f, 1.05f, 560.0f, 22.0f, 1, 0.03f, false, 0, false, 5.0f},
    {WeaponId::ScatterPike, "SCATTER-PIKE", 4, 0.55f, 1.25f, 480.0f, 11.0f, 7, 0.36f, false, 0, false, 4.5f},
    {WeaponId::TheBeeHive, "THE BEE-HIVE", 8, 0.22f, 1.15f, 340.0f, 14.0f, 1, 0.14f, true, 1, false, 5.0f},
    {WeaponId::RicochetSaw, "RICOCHET SAW", 5, 0.30f, 1.15f, 440.0f, 26.0f, 1, 0.04f, false, 4, false, 7.0f},
    {WeaponId::AnvilCannon, "ANVIL CANNON", 2, 0.72f, 1.40f, 360.0f, 58.0f, 1, 0.02f, false, 0, true, 9.0f},
    {WeaponId::MirrorLock, "MIRROR-LOCK", 8, 0.16f, 1.05f, 640.0f, 15.0f, 2, 0.06f, false, 1, false, 4.5f},
};

inline const WeaponSpec& get_weapon_spec(WeaponId id) {
    return kWeapons[static_cast<size_t>(id)];
}

enum class AspectId : uint8_t {
    Standard = 0,
    Awakened = 1
};

enum class KeepsakeId : uint8_t {
    None = 0,
    CharredCoin,
    VenomVial,
    StormCapacitor,
    AegisShard,
    HourglassGear,
    Count
};

inline const char* get_keepsake_name(KeepsakeId k) {
    switch (k) {
        case KeepsakeId::None: return "NONE";
        case KeepsakeId::CharredCoin: return "CHARRED COIN (+20% DMG)";
        case KeepsakeId::VenomVial: return "VENOM VIAL (+35% DOT)";
        case KeepsakeId::StormCapacitor: return "STORM CAPACITOR (-25% RELOAD)";
        case KeepsakeId::AegisShard: return "AEGIS SHARD (+1 ARM +25% REFLECT)";
        case KeepsakeId::HourglassGear: return "HOURGLASS GEAR (+20% DODGE)";
        case KeepsakeId::Count: break;
    }
    return "NONE";
}

inline const char* get_aspect_name(WeaponId id, AspectId aspect) {
    if (aspect == AspectId::Standard) return "STOCK";
    switch (id) {
        case WeaponId::RevolverOfAsh: return "ASPECT OF CINDER";
        case WeaponId::ScatterPike: return "ASPECT OF TEMPEST";
        case WeaponId::TheBeeHive: return "ASPECT OF SWARM";
        case WeaponId::RicochetSaw: return "ASPECT OF RAZOR";
        case WeaponId::AnvilCannon: return "ASPECT OF TITAN";
        case WeaponId::MirrorLock: return "ASPECT OF PRISM";
        case WeaponId::Count: break;
    }
    return "STOCK";
}

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

inline float vec_len(Vec2 v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

inline Vec2 vec_norm(Vec2 v) {
    float l = vec_len(v);
    if (l < 1e-5f) return {1.0f, 0.0f};
    return {v.x / l, v.y / l};
}

struct Bullet {
    bool active = false;
    bool from_player = false;
    bool homing = false;
    bool reflected = false;
    bool burning = false;
    bool explosive = false;
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float radius = 5.0f;
    float damage = 10.0f;
    float life = 2.5f;
    int bounces_left = 0;
};

enum class BiomeId : uint8_t {
    BrassCatacombs = 0,
    GunpowderFoundry,
    ClockworkVault
};

enum class EnemyKind : uint8_t {
    ShellKin = 0,
    ShotgunDeacon,
    BouncerCog,
    SniperLantern,
    GrandCaliberBoss,
    CrucibleBrute,
    FuseImp,
    FurnaceWardenBoss,
    PendulumKnight,
    PrismTurret,
    ChronosAutomatonBoss
};

struct Enemy {
    bool active = false;
    EnemyKind kind = EnemyKind::ShellKin;
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float radius = 16.0f;
    float hp = 50.0f;
    float max_hp = 50.0f;
    float fire_timer = 1.0f;
    float special_timer = 0.0f;
    float burn_timer = 0.0f;
    float poison_timer = 0.0f;
    float stasis_timer = 0.0f;
    float aim_angle = 0.0f;
    float hit_flash = 0.0f;
    bool phase2 = false;
    bool is_elite = false;
};

enum class TableState : uint8_t {
    Unflipped = 0,
    Flipped,
    Destroyed
};

struct CoverTable {
    bool active = false;
    TableState state = TableState::Unflipped;
    float x = 0.0f;
    float y = 0.0f;
    float half_w = 24.0f;
    float half_h = 14.0f;
    float hp = 75.0f;
};

struct BrassUrn {
    bool active = false;
    float x = 0.0f;
    float y = 0.0f;
    float radius = 12.0f;
};

struct MetaSaveData {
    int version = 1;
    int brass_casings = 0;
    int heat_level = 0;
    int best_room = 0;
    int total_kills = 0;
    int total_runs = 0;
    int victories = 0;
    int vitality_rank = 0;
    int armor_rank = 0;
    int blank_rank = 0;
    uint32_t unlocked_weapons_mask = 0x3Fu;
    uint32_t unlocked_aspects_mask = 0u;
    uint32_t selected_aspects_mask = 0u;
    int equipped_keepsake = 0;
    int sfx_volume = 80;
    int bgm_volume = 60;
    bool screen_shake = true;
    bool aim_assist = true;
    bool fullscreen = false;
};

inline bool is_aspect_unlocked(const MetaSaveData& data, WeaponId id) {
    return (data.unlocked_aspects_mask & (1u << static_cast<uint32_t>(id))) != 0u;
}

inline bool is_aspect_selected(const MetaSaveData& data, WeaponId id) {
    return (data.selected_aspects_mask & (1u << static_cast<uint32_t>(id))) != 0u;
}

inline bool buy_or_toggle_aspect(MetaSaveData& data, WeaponId id) {
    uint32_t bit = 1u << static_cast<uint32_t>(id);
    if ((data.unlocked_aspects_mask & bit) != 0u) {
        data.selected_aspects_mask ^= bit;
        return true;
    }
    if (data.brass_casings < 30) return false;
    data.brass_casings -= 30;
    data.unlocked_aspects_mask |= bit;
    data.selected_aspects_mask |= bit;
    return true;
}

inline int upgrade_cost(int slot, int rank) {
    if (slot == 0) return 25 * (rank + 1); // Vitality (max 3)
    if (slot == 1) return 40 * (rank + 1); // Armor (max 2)
    return 35 * (rank + 1);                // Blanks (max 2)
}

inline bool buy_foundry_upgrade(MetaSaveData& data, int slot) {
    if (slot == 0 && data.vitality_rank < 3) {
        int cost = upgrade_cost(0, data.vitality_rank);
        if (data.brass_casings < cost) return false;
        data.brass_casings -= cost;
        data.vitality_rank++;
        return true;
    }
    if (slot == 1 && data.armor_rank < 2) {
        int cost = upgrade_cost(1, data.armor_rank);
        if (data.brass_casings < cost) return false;
        data.brass_casings -= cost;
        data.armor_rank++;
        return true;
    }
    if (slot == 2 && data.blank_rank < 2) {
        int cost = upgrade_cost(2, data.blank_rank);
        if (data.brass_casings < cost) return false;
        data.brass_casings -= cost;
        data.blank_rank++;
        return true;
    }
    return false;
}

inline std::string serialize_save(const MetaSaveData& data) {
    std::ostringstream out;
    out << "version=" << data.version << "\n"
        << "brass_casings=" << data.brass_casings << "\n"
        << "heat_level=" << data.heat_level << "\n"
        << "best_room=" << data.best_room << "\n"
        << "total_kills=" << data.total_kills << "\n"
        << "total_runs=" << data.total_runs << "\n"
        << "victories=" << data.victories << "\n"
        << "vitality_rank=" << data.vitality_rank << "\n"
        << "armor_rank=" << data.armor_rank << "\n"
        << "blank_rank=" << data.blank_rank << "\n"
        << "unlocked_weapons_mask=" << data.unlocked_weapons_mask << "\n"
        << "unlocked_aspects_mask=" << data.unlocked_aspects_mask << "\n"
        << "selected_aspects_mask=" << data.selected_aspects_mask << "\n"
        << "equipped_keepsake=" << data.equipped_keepsake << "\n"
        << "sfx_volume=" << data.sfx_volume << "\n"
        << "bgm_volume=" << data.bgm_volume << "\n"
        << "screen_shake=" << (data.screen_shake ? 1 : 0) << "\n"
        << "aim_assist=" << (data.aim_assist ? 1 : 0) << "\n"
        << "fullscreen=" << (data.fullscreen ? 1 : 0) << "\n";
    return out.str();
}

inline bool deserialize_save(const std::string& text, MetaSaveData& out) {
    if (text.empty()) return false;
    std::istringstream in(text);
    std::string line;
    bool any = false;
    while (std::getline(in, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        try {
            int iv = std::stoi(val);
            if (key == "version") { out.version = iv; any = true; }
            else if (key == "brass_casings") { out.brass_casings = std::max(0, iv); any = true; }
            else if (key == "heat_level") { out.heat_level = std::clamp(iv, 0, 5); any = true; }
            else if (key == "best_room") { out.best_room = std::max(0, iv); any = true; }
            else if (key == "total_kills") { out.total_kills = std::max(0, iv); any = true; }
            else if (key == "total_runs") { out.total_runs = std::max(0, iv); any = true; }
            else if (key == "victories") { out.victories = std::max(0, iv); any = true; }
            else if (key == "vitality_rank") { out.vitality_rank = std::clamp(iv, 0, 3); any = true; }
            else if (key == "armor_rank") { out.armor_rank = std::clamp(iv, 0, 2); any = true; }
            else if (key == "blank_rank") { out.blank_rank = std::clamp(iv, 0, 2); any = true; }
            else if (key == "unlocked_weapons_mask") { out.unlocked_weapons_mask = static_cast<uint32_t>(std::max(1, iv)); any = true; }
            else if (key == "unlocked_aspects_mask") { out.unlocked_aspects_mask = static_cast<uint32_t>(std::max(0, iv)); any = true; }
            else if (key == "selected_aspects_mask") { out.selected_aspects_mask = static_cast<uint32_t>(std::max(0, iv)); any = true; }
            else if (key == "equipped_keepsake") { out.equipped_keepsake = std::clamp(iv, 0, static_cast<int>(KeepsakeId::Count) - 1); any = true; }
            else if (key == "sfx_volume") { out.sfx_volume = std::clamp(iv, 0, 100); any = true; }
            else if (key == "bgm_volume") { out.bgm_volume = std::clamp(iv, 0, 100); any = true; }
            else if (key == "screen_shake") { out.screen_shake = (iv != 0); any = true; }
            else if (key == "aim_assist") { out.aim_assist = (iv != 0); any = true; }
            else if (key == "fullscreen") { out.fullscreen = (iv != 0); any = true; }
        } catch (...) {
            continue;
        }
    }
    return any;
}

struct PlayerInput {
    float move_x = 0.0f;
    float move_y = 0.0f;
    float aim_x = 1.0f;
    float aim_y = 0.0f;
    bool fire_held = false;
    bool dodge_pressed = false;
    bool bash_or_reload_pressed = false;
    bool blank_pressed = false;
    bool swap_pressed = false;
    bool interact_pressed = false;
};

struct WeaponState {
    WeaponId id = WeaponId::RevolverOfAsh;
    AspectId aspect = AspectId::Standard;
    int ammo = 6;
    bool reloading = false;
    float reload_timer = 0.0f;
    float fire_timer = 0.0f;
    bool active_reload_attempted = false;
};

struct Player {
    float x = kArenaWidth * 0.5f;
    float y = kArenaHeight * 0.72f;
    float radius = 14.0f;
    float aim_angle = -kPi * 0.5f;

    int hp = 100;
    int max_hp = 100;
    int armor = 1;
    int blanks = 2;

    float dodge_timer = 0.0f;
    float dodge_cooldown = 0.0f;
    float dodge_vx = 0.0f;
    float dodge_vy = 0.0f;
    bool dodge_refunded_this_roll = false;

    float bash_timer = 0.0f;
    float bash_cooldown = 0.0f;
    float invuln_timer = 0.0f;

    int active_slot = 0;
    WeaponState slots[2]{};
    PatronId boons[4]{PatronId::None, PatronId::None, PatronId::None, PatronId::None};
    KeepsakeId keepsake = KeepsakeId::None;
};

struct HazardPool {
    bool active = false;
    float x = 0.0f;
    float y = 0.0f;
    float radius = 34.0f;
    float life = 3.0f;
};

enum class RunPhase : uint8_t {
    Combat = 0,
    BoonDraft,
    ShrineShop,
    Victory,
    GameOver
};

struct FrameEvents {
    bool sfx_shoot = false;
    bool sfx_reload_ok = false;
    bool sfx_deflect = false;
    bool sfx_blank = false;
    bool sfx_table_flip = false;
    bool sfx_hurt = false;
    bool sfx_urn_break = false;
};

class GameWorld {
public:
    static constexpr size_t kMaxBullets = 512;
    static constexpr size_t kMaxEnemies = 32;
    static constexpr size_t kMaxHazards = 24;
    static constexpr size_t kMaxTables = 6;
    static constexpr size_t kMaxUrns = 8;

    Player player{};
    std::array<Bullet, kMaxBullets> bullets{};
    std::array<Enemy, kMaxEnemies> enemies{};
    std::array<HazardPool, kMaxHazards> hazards{};
    std::array<CoverTable, kMaxTables> tables{};
    std::array<BrassUrn, kMaxUrns> urns{};

    RunPhase phase = RunPhase::Combat;
    int room_index = 1;
    int total_rooms = 15;
    bool endless_mode = false;
    int heat_level = 0;
    int kills = 0;
    int elites_slain = 0;
    int urns_broken = 0;
    int casings_earned = 0;
    int reflected_count = 0;
    int active_reloads = 0;
    int lightning_arcs = 0;
    int flipped_tables = 0;
    float run_time_sec = 0.0f;
    float damage_dealt = 0.0f;
    float blank_flash_timer = 0.0f;
    float shake_timer = 0.0f;
    float shake_intensity = 0.0f;
    float hit_stop_timer = 0.0f;
    bool screen_shake_enabled = true;
    bool aim_assist_enabled = true;
    uint32_t rng_state = 0xC4A3B317u;

    FrameEvents events{};
    std::array<Boon, 3> draft_choices{};

    GameWorld() { reset(WeaponId::RevolverOfAsh, WeaponId::TheBeeHive); }

    void reset(WeaponId primary, WeaponId secondary, int heat = 0) {
        player = Player{};
        player.slots[0].id = primary;
        player.slots[0].ammo = get_weapon_spec(primary).mag_size;
        player.slots[1].id = secondary;
        player.slots[1].ammo = get_weapon_spec(secondary).mag_size;

        for (auto& b : bullets) b.active = false;
        for (auto& e : enemies) e.active = false;
        for (auto& h : hazards) h.active = false;
        for (auto& t : tables) t.active = false;
        for (auto& u : urns) u.active = false;

        phase = RunPhase::Combat;
        room_index = 1;
        total_rooms = 15;
        endless_mode = false;
        heat_level = std::clamp(heat, 0, 5);
        kills = 0;
        elites_slain = 0;
        urns_broken = 0;
        casings_earned = 0;
        reflected_count = 0;
        active_reloads = 0;
        lightning_arcs = 0;
        flipped_tables = 0;
        run_time_sec = 0.0f;
        damage_dealt = 0.0f;
        blank_flash_timer = 0.0f;
        shake_timer = 0.0f;
        shake_intensity = 0.0f;
        hit_stop_timer = 0.0f;
        events = FrameEvents{};
        spawn_room(room_index);
    }

    static int effective_mag_size(const WeaponState& w) {
        int mag = get_weapon_spec(w.id).mag_size;
        if (w.id == WeaponId::TheBeeHive && w.aspect == AspectId::Awakened) mag += 2;
        return mag;
    }

    static float effective_fire_cooldown(const WeaponState& w) {
        float cd = get_weapon_spec(w.id).fire_cooldown;
        if (w.id == WeaponId::TheBeeHive && w.aspect == AspectId::Awakened) cd *= 0.78f;
        return cd;
    }

    void apply_meta_upgrades(const MetaSaveData& meta) {
        player.max_hp = 100 + meta.vitality_rank * 15;
        player.hp = player.max_hp;
        player.keepsake = static_cast<KeepsakeId>(std::clamp(meta.equipped_keepsake, 0, static_cast<int>(KeepsakeId::Count) - 1));
        player.armor = 1 + meta.armor_rank + (player.keepsake == KeepsakeId::AegisShard ? 1 : 0);
        player.blanks = 2 + meta.blank_rank;
        screen_shake_enabled = meta.screen_shake;
        aim_assist_enabled = meta.aim_assist;
        for (int i = 0; i < 2; ++i) {
            player.slots[i].aspect = is_aspect_selected(meta, player.slots[i].id)
                                         ? AspectId::Awakened
                                         : AspectId::Standard;
            player.slots[i].ammo = effective_mag_size(player.slots[i]);
        }
    }

    void enter_endless_spire() {
        endless_mode = true;
        total_rooms = 999;
        room_index = 16;
        phase = RunPhase::Combat;
        spawn_room(room_index);
    }

    BiomeId current_biome() const {
        int cycle_room = ((room_index - 1) % 15) + 1;
        if (cycle_room <= 5) return BiomeId::BrassCatacombs;
        if (cycle_room <= 10) return BiomeId::GunpowderFoundry;
        return BiomeId::ClockworkVault;
    }

    WeaponState& current_weapon() { return player.slots[player.active_slot]; }
    const WeaponState& current_weapon() const { return player.slots[player.active_slot]; }

    bool has_boon(BoonSlot slot, PatronId patron) const {
        return player.boons[static_cast<size_t>(slot)] == patron;
    }

    bool has_patron(PatronId patron) const {
        for (int i = 0; i < 4; ++i) {
            if (player.boons[i] == patron) return true;
        }
        return false;
    }

    bool has_duo_acid_rain() const {
        return has_patron(PatronId::Keraunos) && has_patron(PatronId::Miasma);
    }
    bool has_duo_molten_mirror() const {
        return has_patron(PatronId::Aegis9) && has_patron(PatronId::Pyre);
    }
    bool has_duo_overclocked() const {
        return has_patron(PatronId::Kronik) && has_patron(PatronId::Keraunos);
    }
    bool has_duo_volt_venom() const {
        return has_patron(PatronId::Miasma) && has_patron(PatronId::Aegis9);
    }
    bool has_duo_chrono_forge() const {
        return has_patron(PatronId::Kronik) && has_patron(PatronId::Pyre);
    }
    bool has_duo_iron_tempest() const {
        return has_patron(PatronId::Keraunos) && has_patron(PatronId::Pyre);
    }

    void grant_boon(PatronId patron, BoonSlot slot) {
        player.boons[static_cast<size_t>(slot)] = patron;
    }

    void choose_draft_boon(int idx) {
        if (phase != RunPhase::BoonDraft || idx < 0 || idx >= 3) return;
        const auto& choice = draft_choices[static_cast<size_t>(idx)];
        grant_boon(choice.patron, choice.slot);
        room_index++;
        phase = RunPhase::Combat;
        spawn_room(room_index);
    }

    void choose_shrine_option(int idx) {
        if (phase != RunPhase::ShrineShop) return;
        if (idx == 0 && casings_earned >= 15) {
            casings_earned -= 15;
            player.hp = std::min(player.max_hp, player.hp + 35);
            player.armor = std::min(4, player.armor + 1);
        } else if (idx == 1 && casings_earned >= 12) {
            casings_earned -= 12;
            player.blanks = std::min(4, player.blanks + 2);
        }
        // idx == 2 (or after buying) advances to next biome with a Boon
        if (idx == 2) {
            grant_boon(draft_choices[0].patron, draft_choices[0].slot);
            room_index++;
            phase = RunPhase::Combat;
            spawn_room(room_index);
        }
    }

    void jump_to_room(int room) {
        room_index = std::clamp(room, 1, total_rooms);
        phase = RunPhase::Combat;
        spawn_room(room_index);
    }

    void step(float dt, const PlayerInput& in) {
        events = FrameEvents{};
        if (blank_flash_timer > 0.0f) blank_flash_timer = std::max(0.0f, blank_flash_timer - dt);
        if (shake_timer > 0.0f) shake_timer = std::max(0.0f, shake_timer - dt);
        if (phase != RunPhase::Combat) return;
        if (hit_stop_timer > 0.0f) {
            hit_stop_timer = std::max(0.0f, hit_stop_timer - dt);
            return;
        }
        run_time_sec += dt;

        update_player(dt, in);
        update_enemies(dt);
        update_bullets(dt);
        update_hazards(dt);
        check_room_clear();
    }

    int active_enemy_count() const {
        int c = 0;
        for (const auto& e : enemies) {
            if (e.active) c++;
        }
        return c;
    }

    int active_enemy_bullet_count() const {
        int c = 0;
        for (const auto& b : bullets) {
            if (b.active && !b.from_player) c++;
        }
        return c;
    }

private:
    float rand_unit() {
        rng_state ^= rng_state << 13;
        rng_state ^= rng_state >> 17;
        rng_state ^= rng_state << 5;
        return static_cast<float>(rng_state & 0xFFFFu) / 65535.0f;
    }

    float rand_range(float lo, float hi) {
        return lo + (hi - lo) * rand_unit();
    }

    void add_shake(float duration, float intensity) {
        if (!screen_shake_enabled) return;
        shake_timer = std::max(shake_timer, duration);
        shake_intensity = std::max(shake_intensity, intensity);
    }

    void spawn_bullet(bool from_player, float x, float y, float vx, float vy,
                      float radius, float damage, bool homing = false,
                      bool burning = false, int bounces = 0, bool explosive = false) {
        for (auto& b : bullets) {
            if (!b.active) {
                b.active = true;
                b.from_player = from_player;
                b.homing = homing;
                b.reflected = false;
                b.burning = burning;
                b.explosive = explosive;
                b.x = x;
                b.y = y;
                b.vx = vx;
                b.vy = vy;
                b.radius = radius;
                b.damage = damage;
                b.life = 3.0f;
                b.bounces_left = bounces;
                return;
            }
        }
    }

    void spawn_urn(float x, float y) {
        for (auto& u : urns) {
            if (!u.active) {
                u.active = true;
                u.x = x;
                u.y = y;
                return;
            }
        }
    }

    void break_urn(BrassUrn& u) {
        if (!u.active) return;
        u.active = false;
        urns_broken++;
        casings_earned += 3 + heat_level;
        events.sfx_urn_break = true;
        if (urns_broken % 3 == 0) {
            if (player.hp < player.max_hp) {
                player.hp = std::min(player.max_hp, player.hp + 8);
            } else {
                auto& w = current_weapon();
                w.ammo = std::min(effective_mag_size(w), w.ammo + 1);
            }
        }
    }

    void spawn_hazard(float x, float y) {
        for (auto& h : hazards) {
            if (!h.active) {
                h.active = true;
                h.x = x;
                h.y = y;
                h.radius = 34.0f;
                h.life = 3.0f;
                return;
            }
        }
    }

    void spawn_enemy(EnemyKind kind, float x, float y, bool elite = false) {
        for (auto& e : enemies) {
            if (!e.active) {
                e.active = true;
                e.kind = kind;
                e.x = x;
                e.y = y;
                e.vx = 0.0f;
                e.vy = 0.0f;
                e.burn_timer = 0.0f;
                e.poison_timer = 0.0f;
                e.stasis_timer = 0.0f;
                e.phase2 = false;
                e.is_elite = elite;
                e.special_timer = 0.0f;
                switch (kind) {
                    case EnemyKind::ShellKin:
                        e.radius = 15.0f;
                        e.max_hp = 55.0f;
                        e.fire_timer = rand_range(0.6f, 1.4f);
                        break;
                    case EnemyKind::ShotgunDeacon:
                        e.radius = 19.0f;
                        e.max_hp = 95.0f;
                        e.fire_timer = rand_range(1.1f, 1.8f);
                        break;
                    case EnemyKind::BouncerCog:
                        e.radius = 16.0f;
                        e.max_hp = 70.0f;
                        e.vx = (rand_unit() > 0.5f ? 1.0f : -1.0f) * 145.0f;
                        e.vy = (rand_unit() > 0.5f ? 1.0f : -1.0f) * 145.0f;
                        e.fire_timer = 1.2f;
                        break;
                    case EnemyKind::SniperLantern:
                        e.radius = 15.0f;
                        e.max_hp = 60.0f;
                        e.fire_timer = 1.8f;
                        break;
                    case EnemyKind::GrandCaliberBoss:
                        e.radius = 34.0f;
                        e.max_hp = 720.0f;
                        e.fire_timer = 0.8f;
                        break;
                    case EnemyKind::CrucibleBrute:
                        e.radius = 22.0f;
                        e.max_hp = 120.0f;
                        e.fire_timer = rand_range(1.2f, 1.8f);
                        break;
                    case EnemyKind::FuseImp:
                        e.radius = 13.0f;
                        e.max_hp = 38.0f;
                        e.fire_timer = 1.4f;
                        break;
                    case EnemyKind::FurnaceWardenBoss:
                        e.radius = 36.0f;
                        e.max_hp = 920.0f;
                        e.fire_timer = 0.75f;
                        break;
                    case EnemyKind::PendulumKnight:
                        e.radius = 20.0f;
                        e.max_hp = 140.0f;
                        e.fire_timer = 1.4f;
                        break;
                    case EnemyKind::PrismTurret:
                        e.radius = 17.0f;
                        e.max_hp = 85.0f;
                        e.fire_timer = 1.6f;
                        break;
                    case EnemyKind::ChronosAutomatonBoss:
                        e.radius = 38.0f;
                        e.max_hp = 1150.0f;
                        e.fire_timer = 0.65f;
                        break;
                }
                e.max_hp *= (1.0f + 0.12f * static_cast<float>(heat_level));
                if (e.is_elite) {
                    e.max_hp *= 1.6f;
                    e.fire_timer *= 0.82f;
                }
                e.hp = e.max_hp;
                return;
            }
        }
    }

    void spawn_room(int room) {
        for (auto& b : bullets) b.active = false;
        for (auto& e : enemies) e.active = false;
        for (auto& h : hazards) h.active = false;
        for (auto& t : tables) t.active = false;
        for (auto& u : urns) u.active = false;

        player.x = kArenaWidth * 0.5f;
        player.y = kArenaHeight * 0.78f;
        player.blanks = std::min(3, player.blanks + 1);

        // Spawn Cover Tables (Gungeon style)
        int table_count = (room == 5 || room == 10 || room >= total_rooms) ? 2 : 3;
        for (int i = 0; i < table_count; ++i) {
            tables[i].active = true;
            tables[i].state = TableState::Unflipped;
            tables[i].hp = 75.0f;
            tables[i].x = 240.0f + static_cast<float>(i) * 240.0f;
            tables[i].y = kArenaHeight * 0.58f;
        }

        // Spawn Destructible Brass Urns in corners/sides
        spawn_urn(kWallMargin + 50.0f, kWallMargin + 50.0f);
        spawn_urn(kArenaWidth - kWallMargin - 50.0f, kWallMargin + 50.0f);
        spawn_urn(kWallMargin + 50.0f, kArenaHeight - kWallMargin - 50.0f);
        spawn_urn(kArenaWidth - kWallMargin - 50.0f, kArenaHeight - kWallMargin - 50.0f);

        if (room == 5) {
            spawn_enemy(EnemyKind::GrandCaliberBoss, kArenaWidth * 0.5f, kArenaHeight * 0.28f);
            return;
        }
        if (room == 10) {
            spawn_enemy(EnemyKind::FurnaceWardenBoss, kArenaWidth * 0.5f, kArenaHeight * 0.26f);
            return;
        }
        if (room == 15) {
            spawn_enemy(EnemyKind::ChronosAutomatonBoss, kArenaWidth * 0.5f, kArenaHeight * 0.25f);
            return;
        }
        if (room > 15 && room % 5 == 0) {
            int boss_cycle = (room / 5) % 3;
            EnemyKind bk = (boss_cycle == 1) ? EnemyKind::GrandCaliberBoss
                         : (boss_cycle == 2) ? EnemyKind::FurnaceWardenBoss
                                             : EnemyKind::ChronosAutomatonBoss;
            spawn_enemy(bk, kArenaWidth * 0.5f, kArenaHeight * 0.25f);
            float scale = 1.0f + 0.12f * static_cast<float>(room - 15);
            for (auto& e : enemies) {
                if (e.active) {
                    e.hp *= scale;
                    e.max_hp *= scale;
                }
            }
            return;
        }

        int cycle_room = ((room - 1) % 15) + 1;
        bool foundry = (cycle_room >= 6 && cycle_room <= 10);
        bool vault = (cycle_room >= 11);
        int base_count = vault ? (5 + (cycle_room - 10)) : (foundry ? (4 + (cycle_room - 5)) : (3 + cycle_room));
        int count = (room > 15) ? std::min(14, base_count + (room - 15) / 2) : base_count;
        for (int i = 0; i < count; ++i) {
            float x = rand_range(kWallMargin + 60.0f, kArenaWidth - kWallMargin - 60.0f);
            float y = rand_range(kWallMargin + 40.0f, kArenaHeight * 0.42f);
            EnemyKind kind = EnemyKind::ShellKin;
            if (vault) {
                int roll = (i + room) % 4;
                if (roll == 0) kind = EnemyKind::PendulumKnight;
                else if (roll == 1) kind = EnemyKind::PrismTurret;
                else if (roll == 2) kind = EnemyKind::FuseImp;
                else kind = EnemyKind::CrucibleBrute;
            } else if (foundry) {
                int roll = (i + room) % 4;
                if (roll == 0) kind = EnemyKind::CrucibleBrute;
                else if (roll == 1) kind = EnemyKind::FuseImp;
                else if (roll == 2) kind = EnemyKind::SniperLantern;
                else kind = EnemyKind::BouncerCog;
            } else {
                int roll = (i + room) % 4;
                if (roll == 1) kind = EnemyKind::ShotgunDeacon;
                else if (roll == 2) kind = EnemyKind::BouncerCog;
                else if (roll == 3 && cycle_room >= 2) kind = EnemyKind::SniperLantern;
            }
            bool elite = (room >= 3 && (i % 3 == 0));
            spawn_enemy(kind, x, y, elite);
        }
        if (room > 15) {
            float scale = 1.0f + 0.10f * static_cast<float>(room - 15);
            for (auto& e : enemies) {
                if (e.active) {
                    e.hp *= scale;
                    e.max_hp *= scale;
                }
            }
        }
    }

    void trigger_chain_lightning(float origin_x, float origin_y, float dmg) {
        int hits = 0;
        for (auto& e : enemies) {
            if (!e.active) continue;
            float dx = e.x - origin_x;
            float dy = e.y - origin_y;
            if (dx * dx + dy * dy <= 280.0f * 280.0f) {
                float final_dmg = dmg;
                if (has_duo_acid_rain() && e.poison_timer > 0.0f) {
                    final_dmg *= 1.6f; // Acid Rain Duo bonus
                }
                if (has_duo_iron_tempest()) {
                    e.burn_timer = 2.0f;
                }
                damage_enemy(e, final_dmg);
                lightning_arcs++;
                if (++hits >= 3) break;
            }
        }
    }

    void update_player(float dt, const PlayerInput& in) {
        if (player.invuln_timer > 0.0f) player.invuln_timer = std::max(0.0f, player.invuln_timer - dt);
        if (player.dodge_cooldown > 0.0f) player.dodge_cooldown = std::max(0.0f, player.dodge_cooldown - dt);
        if (player.bash_cooldown > 0.0f) player.bash_cooldown = std::max(0.0f, player.bash_cooldown - dt);
        if (player.bash_timer > 0.0f) player.bash_timer = std::max(0.0f, player.bash_timer - dt);

        if (in.swap_pressed) {
            player.active_slot = 1 - player.active_slot;
        }

        // Flip nearby cover table (A / F)
        if (in.interact_pressed) {
            for (auto& t : tables) {
                if (!t.active || t.state != TableState::Unflipped) continue;
                float dx = t.x - player.x;
                float dy = t.y - player.y;
                if (dx * dx + dy * dy <= 64.0f * 64.0f) {
                    t.state = TableState::Flipped;
                    flipped_tables++;
                    events.sfx_table_flip = true;
                    break;
                }
            }
        }

        float aim_mag = std::sqrt(in.aim_x * in.aim_x + in.aim_y * in.aim_y);
        if (aim_mag > 0.2f) {
            float raw_angle = std::atan2(in.aim_y, in.aim_x);
            if (aim_assist_enabled) {
                float best_diff = 0.22f; // ~12.6 deg cone
                float best_ang = raw_angle;
                for (const auto& e : enemies) {
                    if (!e.active) continue;
                    float dx = e.x - player.x;
                    float dy = e.y - player.y;
                    if (dx * dx + dy * dy > 420.0f * 420.0f) continue;
                    float ea = std::atan2(dy, dx);
                    float diff = std::atan2(std::sin(ea - raw_angle), std::cos(ea - raw_angle));
                    if (std::abs(diff) < std::abs(best_diff)) {
                        best_diff = diff;
                        best_ang = raw_angle + diff * 0.35f;
                    }
                }
                player.aim_angle = best_ang;
            } else {
                player.aim_angle = raw_angle;
            }
        }

        // Dodge Roll (LT)
        if (in.dodge_pressed && player.dodge_timer <= 0.0f && player.dodge_cooldown <= 0.0f) {
            Vec2 dir = vec_norm({in.move_x, in.move_y});
            if (std::abs(in.move_x) < 0.1f && std::abs(in.move_y) < 0.1f) {
                dir = {std::cos(player.aim_angle), std::sin(player.aim_angle)};
            }
            player.dodge_timer = (player.keepsake == KeepsakeId::HourglassGear) ? 0.312f : 0.26f;
            player.dodge_cooldown = (player.keepsake == KeepsakeId::HourglassGear) ? 0.336f : 0.42f;
            player.dodge_vx = dir.x * 460.0f;
            player.dodge_vy = dir.y * 460.0f;
            player.dodge_refunded_this_roll = false;

            if (has_boon(BoonSlot::DodgeRoll, PatronId::Pyre)) {
                spawn_hazard(player.x, player.y);
            }
            if (has_boon(BoonSlot::DodgeRoll, PatronId::Keraunos)) {
                trigger_chain_lightning(player.x, player.y, 18.0f);
            }
        }

        if (player.dodge_timer > 0.0f) {
            player.dodge_timer = std::max(0.0f, player.dodge_timer - dt);
            player.x += player.dodge_vx * dt;
            player.y += player.dodge_vy * dt;

            if (!player.dodge_refunded_this_roll) {
                for (auto& b : bullets) {
                    if (!b.active || b.from_player) continue;
                    float dx = b.x - player.x;
                    float dy = b.y - player.y;
                    if (dx * dx + dy * dy <= (player.radius + b.radius + 6.0f) * (player.radius + b.radius + 6.0f)) {
                        auto& w = current_weapon();
                        const int mag = effective_mag_size(w);
                        if (w.ammo < mag) {
                            w.ammo++;
                        }
                        if (has_boon(BoonSlot::DodgeRoll, PatronId::Aegis9)) {
                            b.from_player = true;
                            b.reflected = true;
                            b.burning = has_duo_molten_mirror();
                            b.vx = -b.vx * 1.5f;
                            b.vy = -b.vy * 1.5f;
                            b.damage = (player.keepsake == KeepsakeId::AegisShard) ? 35.0f : 28.0f;
                            reflected_count++;
                            events.sfx_deflect = true;
                        }
                        player.dodge_refunded_this_roll = true;
                        break;
                    }
                }
            }
        } else {
            Vec2 move{in.move_x, in.move_y};
            float mlen = vec_len(move);
            if (mlen > 1.0f) move = {move.x / mlen, move.y / mlen};
            player.x += move.x * 235.0f * dt;
            player.y += move.y * 235.0f * dt;
        }

        player.x = std::clamp(player.x, kWallMargin + player.radius, kArenaWidth - kWallMargin - player.radius);
        player.y = std::clamp(player.y, kWallMargin + player.radius, kArenaHeight - kWallMargin - player.radius);

        // Soul Blank (LB)
        if (in.blank_pressed && player.blanks > 0) {
            player.blanks--;
            blank_flash_timer = 0.28f;
            events.sfx_blank = true;
            add_shake(0.22f, 7.0f);
            hit_stop_timer = std::max(hit_stop_timer, 0.038f);
            for (auto& b : bullets) {
                if (b.active && !b.from_player) {
                    if (has_boon(BoonSlot::SoulBlank, PatronId::Aegis9)) {
                        b.from_player = true;
                        b.homing = true;
                        b.reflected = true;
                        b.burning = has_duo_molten_mirror();
                        b.damage = 18.0f;
                        reflected_count++;
                    } else {
                        b.active = false;
                    }
                }
            }
            if (has_boon(BoonSlot::SoulBlank, PatronId::Keraunos)) {
                trigger_chain_lightning(player.x, player.y, 45.0f);
            }
            if (has_boon(BoonSlot::SoulBlank, PatronId::Pyre)) {
                for (auto& e : enemies) {
                    if (e.active) {
                        e.burn_timer = 3.0f;
                        damage_enemy(e, 25.0f);
                    }
                }
            }
            if (has_boon(BoonSlot::SoulBlank, PatronId::Miasma)) {
                for (auto& e : enemies) {
                    if (e.active) {
                        e.poison_timer = 4.0f;
                    }
                }
            }
        }

        // Weapon cooldowns & Active Reload / Gun-Bash (RB)
        auto& w = current_weapon();
        const auto& spec = get_weapon_spec(w.id);
        if (w.fire_timer > 0.0f) w.fire_timer = std::max(0.0f, w.fire_timer - dt);

        if (w.reloading) {
            w.reload_timer -= dt;
            float reload_total = spec.reload_time * (player.keepsake == KeepsakeId::StormCapacitor ? 0.75f : 1.0f);
            float progress = 1.0f - (w.reload_timer / reload_total);
            if (in.bash_or_reload_pressed && !w.active_reload_attempted) {
                w.active_reload_attempted = true;
                if (progress >= 0.45f && progress <= 0.78f) {
                    w.reloading = false;
                    w.reload_timer = 0.0f;
                    w.ammo = effective_mag_size(w);
                    active_reloads++;
                    events.sfx_reload_ok = true;
                    if (has_boon(BoonSlot::ActiveReload, PatronId::Keraunos)) {
                        trigger_chain_lightning(player.x, player.y, 32.0f);
                    }
                    if (has_boon(BoonSlot::ActiveReload, PatronId::Aegis9)) {
                        player.armor = std::min(3, player.armor + 1);
                    }
                }
            }
            if (w.reloading && w.reload_timer <= 0.0f) {
                w.reloading = false;
                w.reload_timer = 0.0f;
                w.ammo = effective_mag_size(w);
            }
        } else if (in.bash_or_reload_pressed && player.bash_cooldown <= 0.0f) {
            player.bash_timer = 0.16f;
            player.bash_cooldown = 0.35f;
            float bash_cx = player.x + std::cos(player.aim_angle) * 28.0f;
            float bash_cy = player.y + std::sin(player.aim_angle) * 28.0f;
            for (auto& b : bullets) {
                if (!b.active || b.from_player) continue;
                float dx = b.x - bash_cx;
                float dy = b.y - bash_cy;
                if (dx * dx + dy * dy <= 44.0f * 44.0f) {
                    b.from_player = true;
                    b.reflected = true;
                    b.burning = has_duo_molten_mirror();
                    b.vx = std::cos(player.aim_angle) * 520.0f;
                    b.vy = std::sin(player.aim_angle) * 520.0f;
                    b.damage = (player.keepsake == KeepsakeId::AegisShard) ? 35.0f : 28.0f;
                    reflected_count++;
                    events.sfx_deflect = true;
                    add_shake(0.08f, 3.0f);
                    hit_stop_timer = std::max(hit_stop_timer, 0.032f);
                }
            }
            float bash_r = has_duo_volt_venom() ? 60.0f : 36.0f;
            for (auto& e : enemies) {
                if (!e.active) continue;
                float dx = e.x - bash_cx;
                float dy = e.y - bash_cy;
                if (dx * dx + dy * dy <= (e.radius + bash_r) * (e.radius + bash_r)) {
                    damage_enemy(e, 24.0f);
                    if (has_boon(BoonSlot::GunBash, PatronId::Miasma)) e.poison_timer = 4.0f;
                    if (has_boon(BoonSlot::GunBash, PatronId::Kronik)) e.stasis_timer = 2.5f;
                }
            }
            for (auto& u : urns) {
                if (!u.active) continue;
                float dx = u.x - bash_cx;
                float dy = u.y - bash_cy;
                if (dx * dx + dy * dy <= (u.radius + 36.0f) * (u.radius + 36.0f)) {
                    break_urn(u);
                }
            }
        }

        // Firing (RT)
        if (in.fire_held && !w.reloading && w.fire_timer <= 0.0f) {
            float reload_total = spec.reload_time * (player.keepsake == KeepsakeId::StormCapacitor ? 0.75f : 1.0f);
            if (w.ammo <= 0) {
                w.reloading = true;
                w.reload_timer = reload_total;
                w.active_reload_attempted = false;
            } else {
                bool is_last_shot = (w.ammo == 1);
                w.ammo--;
                w.fire_timer = effective_fire_cooldown(w);
                events.sfx_shoot = true;
                add_shake(0.05f, 1.8f);

                float dmg = spec.base_damage * (player.keepsake == KeepsakeId::CharredCoin ? 1.20f : 1.0f);
                int pellets = spec.pellets;
                float spread = spec.spread_rad;
                float spd = spec.projectile_speed;
                int bounces = spec.bounces;
                float bradius = spec.bullet_radius;
                bool ignite = has_boon(BoonSlot::ActiveReload, PatronId::Pyre);
                if (w.id == WeaponId::RevolverOfAsh && is_last_shot) {
                    dmg *= 2.5f;
                    ignite = true;
                }
                if (w.aspect == AspectId::Awakened) {
                    switch (w.id) {
                        case WeaponId::RevolverOfAsh:
                            dmg *= 1.30f;
                            ignite = true;
                            break;
                        case WeaponId::ScatterPike:
                            pellets += 2;
                            spread *= 0.75f;
                            break;
                        case WeaponId::TheBeeHive:
                            break; // Applied via effective_mag_size & effective_fire_cooldown
                        case WeaponId::RicochetSaw:
                            bounces += 2;
                            spd *= 1.25f;
                            break;
                        case WeaponId::AnvilCannon:
                            dmg *= 1.30f;
                            bradius += 4.0f;
                            break;
                        case WeaponId::MirrorLock:
                            dmg *= 1.25f;
                            pellets += 1;
                            break;
                        case WeaponId::Count:
                            break;
                    }
                }

                for (int p = 0; p < pellets; ++p) {
                    float offset = (pellets == 1)
                                       ? rand_range(-spread, spread)
                                       : -spread * 0.5f +
                                             spread * (static_cast<float>(p) / static_cast<float>(pellets - 1));
                    float ang = player.aim_angle + offset;
                    spawn_bullet(true,
                                 player.x + std::cos(ang) * 18.0f,
                                 player.y + std::sin(ang) * 18.0f,
                                 std::cos(ang) * spd,
                                 std::sin(ang) * spd,
                                 bradius, dmg, spec.homing, ignite,
                                 bounces, spec.explosive);
                }

                if (w.ammo == 0) {
                    w.reloading = true;
                    w.reload_timer = reload_total;
                    w.active_reload_attempted = false;
                }
            }
        }
    }

    void damage_player(int amount) {
        if (player.dodge_timer > 0.0f || player.invuln_timer > 0.0f) return;
        player.invuln_timer = 0.75f;
        events.sfx_hurt = true;
        add_shake(0.18f, 6.0f);
        if (player.armor > 0) {
            player.armor--;
            return;
        }
        player.hp = std::max(0, player.hp - amount);
        if (player.hp == 0) {
            phase = RunPhase::GameOver;
        }
    }

    void damage_enemy(Enemy& e, float dmg) {
        if (!e.active) return;
        damage_dealt += std::min(dmg, std::max(0.0f, e.hp));
        e.hp -= dmg;
        e.hit_flash = 0.09f;
        if (e.hp <= 0.0f) {
            e.active = false;
            kills++;
            if (e.is_elite) elites_slain++;
            if (e.is_elite || e.kind == EnemyKind::GrandCaliberBoss ||
                e.kind == EnemyKind::FurnaceWardenBoss ||
                e.kind == EnemyKind::ChronosAutomatonBoss) {
                hit_stop_timer = std::max(hit_stop_timer, 0.045f);
            }
            casings_earned += 2 + heat_level + (e.is_elite ? 4 : 0);
            if (e.kind == EnemyKind::FuseImp) {
                for (int i = 0; i < 6; ++i) {
                    float a = (2.0f * kPi * static_cast<float>(i)) / 6.0f;
                    spawn_bullet(false, e.x, e.y, std::cos(a) * 195.0f, std::sin(a) * 195.0f, 5.5f, 12.0f);
                }
            } else if (e.kind == EnemyKind::CrucibleBrute) {
                spawn_hazard(e.x, e.y);
            }
        }
    }

    void update_enemies(float dt) {
        for (auto& e : enemies) {
            if (!e.active) continue;
            if (e.hit_flash > 0.0f) e.hit_flash = std::max(0.0f, e.hit_flash - dt);

            if (e.burn_timer > 0.0f) {
                e.burn_timer = std::max(0.0f, e.burn_timer - dt);
                float burn_dps = (e.stasis_timer > 0.0f && has_duo_chrono_forge()) ? 28.0f : 14.0f;
                if (player.keepsake == KeepsakeId::VenomVial) burn_dps *= 1.35f;
                damage_enemy(e, burn_dps * dt);
                if (!e.active) continue;
            }
            if (e.poison_timer > 0.0f) {
                e.poison_timer = std::max(0.0f, e.poison_timer - dt);
                float poison_dps = (player.keepsake == KeepsakeId::VenomVial) ? (16.0f * 1.35f) : 16.0f;
                damage_enemy(e, poison_dps * dt);
                if (!e.active) continue;
            }
            if (e.stasis_timer > 0.0f) {
                e.stasis_timer = std::max(0.0f, e.stasis_timer - dt);
                if (has_duo_overclocked()) {
                    damage_enemy(e, 22.0f * dt);
                }
                continue; // Frozen in time!
            }

            float dx = player.x - e.x;
            float dy = player.y - e.y;
            float dist = std::max(1.0f, std::sqrt(dx * dx + dy * dy));
            float ang_to_player = std::atan2(dy, dx);

            if (e.kind == EnemyKind::BouncerCog) {
                e.x += e.vx * dt;
                e.y += e.vy * dt;
                if (e.x < kWallMargin + e.radius || e.x > kArenaWidth - kWallMargin - e.radius) e.vx = -e.vx;
                if (e.y < kWallMargin + e.radius || e.y > kArenaHeight - kWallMargin - e.radius) e.vy = -e.vy;
                e.x = std::clamp(e.x, kWallMargin + e.radius, kArenaWidth - kWallMargin - e.radius);
                e.y = std::clamp(e.y, kWallMargin + e.radius, kArenaHeight - kWallMargin - e.radius);
            } else if (e.kind != EnemyKind::GrandCaliberBoss &&
                       e.kind != EnemyKind::FurnaceWardenBoss &&
                       e.kind != EnemyKind::ChronosAutomatonBoss) {
                float speed = 78.0f;
                if (e.kind == EnemyKind::ShotgunDeacon) speed = 55.0f;
                else if (e.kind == EnemyKind::CrucibleBrute) speed = 46.0f;
                else if (e.kind == EnemyKind::FuseImp) speed = 152.0f;
                else if (e.kind == EnemyKind::PendulumKnight) speed = 96.0f;
                else if (e.kind == EnemyKind::PrismTurret) speed = 0.0f;
                float stop_dist = (e.kind == EnemyKind::FuseImp || e.kind == EnemyKind::PendulumKnight) ? 45.0f : 160.0f;
                if (speed > 0.0f && dist > stop_dist) {
                    e.x += (dx / dist) * speed * dt;
                    e.y += (dy / dist) * speed * dt;
                }
            } else {
                e.special_timer += dt;
                e.x = kArenaWidth * 0.5f + std::sin(e.special_timer * 1.1f) * 220.0f;
                if (!e.phase2 && e.hp <= e.max_hp * 0.5f) {
                    e.phase2 = true;
                }
            }

            e.fire_timer -= dt;
            if (e.fire_timer <= 0.0f) {
                switch (e.kind) {
                    case EnemyKind::ShellKin:
                        e.fire_timer = 1.45f;
                        spawn_bullet(false, e.x, e.y, std::cos(ang_to_player) * 210.0f,
                                     std::sin(ang_to_player) * 210.0f, 6.0f, 12.0f);
                        break;
                    case EnemyKind::ShotgunDeacon:
                        e.fire_timer = 2.0f;
                        for (int i = -2; i <= 2; ++i) {
                            float a = ang_to_player + static_cast<float>(i) * 0.18f;
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 195.0f,
                                         std::sin(a) * 195.0f, 6.0f, 12.0f);
                        }
                        break;
                    case EnemyKind::BouncerCog:
                        e.fire_timer = 1.5f;
                        for (int i = 0; i < 4; ++i) {
                            float a = static_cast<float>(i) * (kPi * 0.5f);
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 185.0f,
                                         std::sin(a) * 185.0f, 6.0f, 12.0f);
                        }
                        break;
                    case EnemyKind::SniperLantern:
                        e.fire_timer = 2.2f;
                        spawn_bullet(false, e.x, e.y, std::cos(ang_to_player) * 410.0f,
                                     std::sin(ang_to_player) * 410.0f, 5.0f, 18.0f);
                        break;
                    case EnemyKind::GrandCaliberBoss: {
                        e.fire_timer = e.phase2 ? 0.55f : 0.85f;
                        int spokes = e.phase2 ? 12 : 8;
                        for (int i = 0; i < spokes; ++i) {
                            float a = e.special_timer * 1.8f +
                                      (2.0f * kPi * static_cast<float>(i) / static_cast<float>(spokes));
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 205.0f,
                                         std::sin(a) * 205.0f, 6.5f, 15.0f);
                        }
                        break;
                    }
                    case EnemyKind::CrucibleBrute:
                        e.fire_timer = 1.95f;
                        for (int i = -2; i <= 2; ++i) {
                            float a = ang_to_player + static_cast<float>(i) * 0.22f;
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 180.0f,
                                         std::sin(a) * 180.0f, 7.0f, 14.0f);
                        }
                        break;
                    case EnemyKind::FuseImp:
                        e.fire_timer = 1.35f;
                        spawn_bullet(false, e.x, e.y, std::cos(ang_to_player) * 235.0f,
                                     std::sin(ang_to_player) * 235.0f, 5.5f, 11.0f);
                        break;
                    case EnemyKind::FurnaceWardenBoss: {
                        e.fire_timer = e.phase2 ? 0.48f : 0.72f;
                        int spokes = e.phase2 ? 14 : 10;
                        for (int i = 0; i < spokes; ++i) {
                            float a = -e.special_timer * 2.1f +
                                      (2.0f * kPi * static_cast<float>(i) / static_cast<float>(spokes));
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 225.0f,
                                         std::sin(a) * 225.0f, 7.0f, 16.0f);
                        }
                        if (e.phase2) {
                            spawn_bullet(false, e.x, e.y, std::cos(ang_to_player) * 320.0f,
                                         std::sin(ang_to_player) * 320.0f, 8.0f, 18.0f);
                        }
                        break;
                    }
                    case EnemyKind::PendulumKnight:
                        e.fire_timer = 1.45f;
                        for (int i = -1; i <= 1; ++i) {
                            float a = ang_to_player + static_cast<float>(i) * 0.16f;
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 245.0f,
                                         std::sin(a) * 245.0f, 6.0f, 14.0f);
                        }
                        break;
                    case EnemyKind::PrismTurret:
                        e.fire_timer = 1.65f;
                        e.special_timer += 0.45f;
                        for (int i = 0; i < 6; ++i) {
                            float a = e.special_timer + (2.0f * kPi * static_cast<float>(i) / 6.0f);
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 215.0f,
                                         std::sin(a) * 215.0f, 5.5f, 13.0f);
                        }
                        break;
                    case EnemyKind::ChronosAutomatonBoss: {
                        e.fire_timer = e.phase2 ? 0.42f : 0.65f;
                        int spokes = e.phase2 ? 16 : 12;
                        for (int i = 0; i < spokes; ++i) {
                            float dir = (i % 2 == 0) ? 1.0f : -1.0f;
                            float a = dir * e.special_timer * 2.2f +
                                      (2.0f * kPi * static_cast<float>(i) / static_cast<float>(spokes));
                            spawn_bullet(false, e.x, e.y, std::cos(a) * 240.0f,
                                         std::sin(a) * 240.0f, 6.5f, 16.0f);
                        }
                        if (e.phase2) {
                            spawn_bullet(false, e.x, e.y, std::cos(ang_to_player) * 380.0f,
                                         std::sin(ang_to_player) * 380.0f, 7.0f, 20.0f);
                        }
                        break;
                    }
                }
            }
            e.aim_angle = ang_to_player;
        }
    }

    void update_bullets(float dt) {
        for (auto& b : bullets) {
            if (!b.active) continue;
            b.life -= dt;
            if (b.life <= 0.0f) {
                b.active = false;
                continue;
            }

            if (b.from_player && b.homing) {
                float best_d2 = 300.0f * 300.0f;
                const Enemy* target = nullptr;
                for (const auto& e : enemies) {
                    if (!e.active) continue;
                    float dx = e.x - b.x;
                    float dy = e.y - b.y;
                    float d2 = dx * dx + dy * dy;
                    if (d2 < best_d2) {
                        best_d2 = d2;
                        target = &e;
                    }
                }
                if (target) {
                    float spd = std::sqrt(b.vx * b.vx + b.vy * b.vy);
                    Vec2 dir = vec_norm({target->x - b.x, target->y - b.y});
                    b.vx = b.vx * 0.90f + dir.x * spd * 0.10f;
                    b.vy = b.vy * 0.90f + dir.y * spd * 0.10f;
                }
            }

            b.x += b.vx * dt;
            b.y += b.vy * dt;

            bool hit_wall = (b.x < kWallMargin || b.x > kArenaWidth - kWallMargin ||
                             b.y < kWallMargin || b.y > kArenaHeight - kWallMargin);
            if (hit_wall) {
                if (b.bounces_left > 0) {
                    b.bounces_left--;
                    if (b.x < kWallMargin || b.x > kArenaWidth - kWallMargin) b.vx = -b.vx;
                    if (b.y < kWallMargin || b.y > kArenaHeight - kWallMargin) b.vy = -b.vy;
                    b.x = std::clamp(b.x, kWallMargin, kArenaWidth - kWallMargin);
                    b.y = std::clamp(b.y, kWallMargin, kArenaHeight - kWallMargin);
                } else {
                    b.active = false;
                    continue;
                }
            }

            // Check Brass Urns
            bool hit_urn = false;
            for (auto& u : urns) {
                if (!u.active) continue;
                float dx = u.x - b.x;
                float dy = u.y - b.y;
                float r = u.radius + b.radius;
                if (dx * dx + dy * dy <= r * r) {
                    break_urn(u);
                    b.active = false;
                    hit_urn = true;
                    break;
                }
            }
            if (hit_urn) continue;

            if (!b.from_player) {
                // Flipped Cover Tables block enemy bullets!
                bool blocked_by_table = false;
                for (auto& t : tables) {
                    if (!t.active || t.state != TableState::Flipped) continue;
                    if (std::abs(b.x - t.x) <= t.half_w + b.radius &&
                        std::abs(b.y - t.y) <= t.half_h + b.radius) {
                        t.hp -= b.damage;
                        if (t.hp <= 0.0f) {
                            t.state = TableState::Destroyed;
                            t.active = false;
                        }
                        b.active = false;
                        blocked_by_table = true;
                        break;
                    }
                }
                if (blocked_by_table) continue;

                float dx = player.x - b.x;
                float dy = player.y - b.y;
                float r = player.radius + b.radius - 2.0f;
                if (dx * dx + dy * dy <= r * r && player.dodge_timer <= 0.0f) {
                    damage_player(static_cast<int>(b.damage));
                    b.active = false;
                }
            } else {
                for (auto& e : enemies) {
                    if (!e.active) continue;
                    float dx = e.x - b.x;
                    float dy = e.y - b.y;
                    float r = e.radius + b.radius;
                    if (dx * dx + dy * dy <= r * r) {
                        if (b.burning) e.burn_timer = 2.5f;
                        float final_dmg = b.damage;
                        if (b.reflected && has_duo_volt_venom() && e.poison_timer > 0.0f) {
                            final_dmg *= 1.35f;
                        }
                        damage_enemy(e, final_dmg);
                        if (b.explosive) {
                            add_shake(0.12f, 4.5f);
                            for (auto& aoe : enemies) {
                                if (!aoe.active || &aoe == &e) continue;
                                float adx = aoe.x - b.x;
                                float ady = aoe.y - b.y;
                                if (adx * adx + ady * ady <= 58.0f * 58.0f) {
                                    damage_enemy(aoe, final_dmg * 0.5f);
                                }
                            }
                        }
                        b.active = false;
                        break;
                    }
                }
            }
        }
    }

    void update_hazards(float dt) {
        for (auto& h : hazards) {
            if (!h.active) continue;
            h.life -= dt;
            if (h.life <= 0.0f) {
                h.active = false;
                continue;
            }
            for (auto& e : enemies) {
                if (!e.active) continue;
                float dx = e.x - h.x;
                float dy = e.y - h.y;
                float r = e.radius + h.radius;
                if (dx * dx + dy * dy <= r * r) {
                    e.burn_timer = 2.0f;
                    damage_enemy(e, 18.0f * dt);
                }
            }
        }
    }

    void check_room_clear() {
        if (active_enemy_count() > 0) return;
        if (!endless_mode && room_index >= total_rooms) {
            phase = RunPhase::Victory;
            return;
        }
        // Pick 3 distinct Boons from the 5-Patron pool
        size_t base = static_cast<size_t>((room_index * 3) % static_cast<int>(kBoonPool.size()));
        for (size_t i = 0; i < 3; ++i) {
            draft_choices[i] = kBoonPool[(base + i * 3) % kBoonPool.size()];
        }
        if (room_index % 5 == 0) {
            phase = RunPhase::ShrineShop;
            return;
        }
        phase = RunPhase::BoonDraft;
    }
};

} // namespace chamberborn
