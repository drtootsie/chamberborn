#if __has_include(<SDL2/SDL.h>)
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#if defined(WINAPI_FAMILY) && (WINAPI_FAMILY == WINAPI_FAMILY_APP)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
int SDL_main(int argc, char* argv[]);
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    return SDL_WinRTRunApp(SDL_main, nullptr);
}
#endif

#include "chamberborn_core.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

namespace {

struct Glyph5x7 {
    char ch;
    uint8_t rows[7];
};

constexpr std::array<Glyph5x7, 46> kFont5x7{{
    {' ', {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'B', {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}},
    {'C', {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}},
    {'D', {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}},
    {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}},
    {'F', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}},
    {'G', {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}},
    {'H', {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'I', {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'J', {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C}},
    {'K', {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}},
    {'L', {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}},
    {'M', {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}},
    {'N', {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11}},
    {'O', {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'P', {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}},
    {'Q', {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D}},
    {'R', {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}},
    {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}},
    {'T', {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}},
    {'U', {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'V', {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}},
    {'W', {0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11}},
    {'X', {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}},
    {'Y', {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}},
    {'Z', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}},
    {'0', {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}},
    {'1', {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'2', {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F}},
    {'3', {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E}},
    {'4', {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}},
    {'5', {0x1F, 0x10, 0x10, 0x1E, 0x01, 0x01, 0x1E}},
    {'6', {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E}},
    {'7', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}},
    {'8', {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}},
    {'9', {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E}},
    {':', {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00}},
    {'/', {0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10}},
    {'-', {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}},
    {'+', {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00}},
    {'%', {0x19, 0x1A, 0x02, 0x04, 0x08, 0x0B, 0x13}},
    {'(', {0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02}},
    {')', {0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08}},
    {'!', {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04}},
    {'.', {0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x04}},
}};

void draw_text(SDL_Renderer* r, const char* text, int x, int y, int scale, SDL_Color col) {
    SDL_SetRenderDrawColor(r, col.r, col.g, col.b, col.a);
    int cx = x;
    for (const char* p = text; *p; ++p) {
        char c = *p;
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        const Glyph5x7* g = &kFont5x7[0];
        for (const auto& entry : kFont5x7) {
            if (entry.ch == c) {
                g = &entry;
                break;
            }
        }
        for (int row = 0; row < 7; ++row) {
            for (int col_i = 0; col_i < 5; ++col_i) {
                if (g->rows[row] & (1 << (4 - col_i))) {
                    SDL_Rect px{cx + col_i * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(r, &px);
                }
            }
        }
        cx += 6 * scale;
    }
}

void draw_circle(SDL_Renderer* r, int cx, int cy, int radius) {
    for (int dy = -radius; dy <= radius; ++dy) {
        int dx_max = static_cast<int>(std::sqrt(static_cast<float>(radius * radius - dy * dy)));
        SDL_RenderDrawLine(r, cx - dx_max, cy + dy, cx + dx_max, cy + dy);
    }
}

void draw_ring(SDL_Renderer* r, int cx, int cy, int radius) {
    constexpr int kSegs = 36;
    for (int i = 0; i < kSegs; ++i) {
        float a0 = (2.0f * chamberborn::kPi * static_cast<float>(i)) / kSegs;
        float a1 = (2.0f * chamberborn::kPi * static_cast<float>(i + 1)) / kSegs;
        SDL_RenderDrawLine(r,
                           cx + static_cast<int>(std::cos(a0) * radius),
                           cy + static_cast<int>(std::sin(a0) * radius),
                           cx + static_cast<int>(std::cos(a1) * radius),
                           cy + static_cast<int>(std::sin(a1) * radius));
    }
}

class ProceduralAudio {
public:
    SDL_AudioDeviceID dev = 0;
    int sample_rate = 44100;
    float sfx_gain = 0.8f;
    float bgm_gain = 0.6f;

    void init() {
        SDL_AudioSpec want{};
        want.freq = sample_rate;
        want.format = AUDIO_S16SYS;
        want.channels = 1;
        want.samples = 1024;
        dev = SDL_OpenAudioDevice(nullptr, 0, &want, nullptr, 0);
        if (dev != 0) {
            SDL_PauseAudioDevice(dev, 0);
        }
    }

    void shutdown() {
        if (dev != 0) {
            SDL_CloseAudioDevice(dev);
            dev = 0;
        }
    }

    void play_tone(float f_start, float f_end, float dur_s, float vol, bool noise = false) {
        if (dev == 0) return;
        int n = static_cast<int>(dur_s * static_cast<float>(sample_rate));
        std::vector<int16_t> buf(static_cast<size_t>(n));
        float phase = 0.0f;
        uint32_t rng = 0x12345678u;
        for (int i = 0; i < n; ++i) {
            float t = static_cast<float>(i) / static_cast<float>(n);
            float env = 1.0f - t;
            float freq = f_start + (f_end - f_start) * t;
            phase += 2.0f * chamberborn::kPi * freq / static_cast<float>(sample_rate);
            float sig = std::sin(phase);
            if (noise) {
                rng ^= rng << 13;
                rng ^= rng >> 17;
                rng ^= rng << 5;
                float nz = (static_cast<float>(rng & 0xFFFFu) / 32768.0f) - 1.0f;
                sig = sig * 0.45f + nz * 0.55f;
            }
            buf[static_cast<size_t>(i)] = static_cast<int16_t>(sig * env * vol * sfx_gain * 32767.0f);
        }
        SDL_QueueAudio(dev, buf.data(), static_cast<uint32_t>(buf.size() * sizeof(int16_t)));
    }

    float bgm_phase = 0.0f;
    int bgm_step = 0;

    void update_bgm(int mode, bool paused_now) {
        if (dev == 0 || bgm_gain <= 0.01f) return;
        const uint32_t target_bytes = static_cast<uint32_t>(sample_rate / 6) * sizeof(int16_t); // ~166ms
        if (SDL_GetQueuedAudioSize(dev) >= target_bytes) return;

        static const float hub_notes[8] = {146.83f, 174.61f, 220.00f, 261.63f, 220.00f, 174.61f, 196.00f, 164.81f};
        static const float combat_notes[8] = {110.00f, 130.81f, 164.81f, 146.83f, 110.00f, 164.81f, 196.00f, 155.56f};
        static const float boss_notes[8] = {98.00f, 116.54f, 146.83f, 196.00f, 110.00f, 155.56f, 185.00f, 220.00f};

        const float* seq = (mode == 0) ? hub_notes : (mode == 2 ? boss_notes : combat_notes);
        float note_freq = seq[bgm_step % 8];
        bgm_step = (bgm_step + 1) % 8;

        int n = sample_rate / 8; // 125ms step
        std::vector<int16_t> buf(static_cast<size_t>(n));
        float vol = bgm_gain * (paused_now ? 0.03f : 0.08f);
        for (int i = 0; i < n; ++i) {
            float t = static_cast<float>(i) / static_cast<float>(n);
            float env = (1.0f - t * 0.65f);
            bgm_phase += 2.0f * chamberborn::kPi * note_freq / static_cast<float>(sample_rate);
            if (bgm_phase > 2.0f * chamberborn::kPi) bgm_phase -= 2.0f * chamberborn::kPi;
            float sig = std::sin(bgm_phase) * 0.7f + std::sin(bgm_phase * 2.0f) * 0.3f;
            buf[static_cast<size_t>(i)] = static_cast<int16_t>(sig * env * vol * 32767.0f);
        }
        SDL_QueueAudio(dev, buf.data(), static_cast<uint32_t>(buf.size() * sizeof(int16_t)));
    }
};

struct VfxParticle {
    bool active = false;
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float life = 0.0f;
    float max_life = 0.25f;
    SDL_Color col{255, 220, 120, 255};
};

enum class ScreenState : uint8_t {
    Title = 0,
    Hub,
    Playing,
    Settings
};

} // namespace

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "CHAMBERBORN — Gungeon x Hades Roguelite",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        static_cast<int>(chamberborn::kArenaWidth),
        static_cast<int>(chamberborn::kArenaHeight) + 64,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) {
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_RenderSetLogicalSize(renderer,
                             static_cast<int>(chamberborn::kArenaWidth),
                             static_cast<int>(chamberborn::kArenaHeight) + 64);

    ProceduralAudio audio;
    audio.init();

    SDL_GameController* pad = nullptr;
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (SDL_IsGameController(i)) {
            pad = SDL_GameControllerOpen(i);
            break;
        }
    }

    std::string save_path;
    if (char* pref = SDL_GetPrefPath("drtootsie", "chamberborn")) {
        save_path = std::string(pref) + "chamberborn_save.txt";
        SDL_free(pref);
    }
    chamberborn::MetaSaveData meta_save{};
    if (!save_path.empty()) {
        std::ifstream ifs(save_path);
        if (ifs) {
            std::string content((std::istreambuf_iterator<char>(ifs)),
                                std::istreambuf_iterator<char>());
            chamberborn::deserialize_save(content, meta_save);
        }
    }
    auto flush_save = [&]() {
        if (save_path.empty()) return;
        std::ofstream ofs(save_path, std::ios::trunc);
        if (ofs) ofs << chamberborn::serialize_save(meta_save);
    };

    int selected_primary = 0;
    int selected_secondary = 2; // TheBeeHive
    ScreenState screen = ScreenState::Title;
    ScreenState settings_return_to = ScreenState::Title;
    int title_cursor = 0;
    int settings_cursor = 0;
    int pause_cursor = 0;
    bool paused = false;
    chamberborn::GameWorld world;
    world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                static_cast<chamberborn::WeaponId>(selected_secondary),
                meta_save.heat_level);
    world.apply_meta_upgrades(meta_save);

    auto apply_settings_to_runtime = [&]() {
        audio.sfx_gain = static_cast<float>(meta_save.sfx_volume) / 100.0f;
        audio.bgm_gain = static_cast<float>(meta_save.bgm_volume) / 100.0f;
        SDL_SetWindowFullscreen(window, meta_save.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
        world.screen_shake_enabled = meta_save.screen_shake;
        world.aim_assist_enabled = meta_save.aim_assist;
    };
    apply_settings_to_runtime();

    auto adjust_setting = [&](int idx, int dir) {
        if (idx == 0) meta_save.sfx_volume = std::clamp(meta_save.sfx_volume + dir * 10, 0, 100);
        else if (idx == 1) meta_save.bgm_volume = std::clamp(meta_save.bgm_volume + dir * 10, 0, 100);
        else if (idx == 2) meta_save.screen_shake = !meta_save.screen_shake;
        else if (idx == 3) meta_save.aim_assist = !meta_save.aim_assist;
        else if (idx == 4) meta_save.fullscreen = !meta_save.fullscreen;
        apply_settings_to_runtime();
        flush_save();
    };
    apply_settings_to_runtime();
    bool run_recorded = false;
    bool running = true;
    uint32_t prev_ticks = SDL_GetTicks();
    bool prev_dodge = false;
    bool prev_bash = false;
    bool prev_blank = false;
    bool prev_swap = false;
    bool prev_interact = false;
    int last_banner_room = -1;
    float banner_timer = 0.0f;
    char banner_text[64] = "";
    auto trigger_rumble = [&](uint16_t lo, uint16_t hi, uint32_t ms) {
        if (pad) SDL_GameControllerRumble(pad, lo, hi, ms);
    };
    std::array<VfxParticle, 64> particles{};
    auto spawn_vfx = [&](float x, float y, float vx, float vy, float life, SDL_Color col) {
        for (auto& p : particles) {
            if (!p.active) {
                p.active = true;
                p.x = x; p.y = y;
                p.vx = vx; p.vy = vy;
                p.life = life; p.max_life = life;
                p.col = col;
                return;
            }
        }
    };

    while (running) {
        uint32_t now = SDL_GetTicks();
        float dt = std::min(0.05f, static_cast<float>(now - prev_ticks) / 1000.0f);
        prev_ticks = now;

        chamberborn::PlayerInput input{};
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = false;
            if (ev.type == SDL_CONTROLLERDEVICEADDED && !pad) {
                pad = SDL_GameControllerOpen(ev.cdevice.which);
            }
            if (ev.type == SDL_KEYDOWN) {
                if (ev.key.keysym.sym == SDLK_ESCAPE) {
                    if (screen == ScreenState::Title) running = false;
                    else if (screen == ScreenState::Hub) screen = ScreenState::Title;
                    else if (screen == ScreenState::Settings) screen = settings_return_to;
                    else if (world.phase == chamberborn::RunPhase::Combat) {
                        paused = !paused;
                        pause_cursor = 0;
                    }
                }
                if (screen == ScreenState::Title) {
                    if (ev.key.keysym.sym == SDLK_UP || ev.key.keysym.sym == SDLK_w) title_cursor = (title_cursor + 2) % 3;
                    if (ev.key.keysym.sym == SDLK_DOWN || ev.key.keysym.sym == SDLK_s) title_cursor = (title_cursor + 1) % 3;
                    if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE) {
                        if (title_cursor == 0) screen = ScreenState::Hub;
                        else if (title_cursor == 1) { settings_return_to = ScreenState::Title; settings_cursor = 0; screen = ScreenState::Settings; }
                        else running = false;
                    }
                } else if (screen == ScreenState::Settings) {
                    if (ev.key.keysym.sym == SDLK_UP || ev.key.keysym.sym == SDLK_w) settings_cursor = (settings_cursor + 5) % 6;
                    if (ev.key.keysym.sym == SDLK_DOWN || ev.key.keysym.sym == SDLK_s) settings_cursor = (settings_cursor + 1) % 6;
                    if (ev.key.keysym.sym == SDLK_LEFT || ev.key.keysym.sym == SDLK_a) adjust_setting(settings_cursor, -1);
                    if (ev.key.keysym.sym == SDLK_RIGHT || ev.key.keysym.sym == SDLK_d) adjust_setting(settings_cursor, 1);
                    if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE) {
                        if (settings_cursor == 5) screen = settings_return_to;
                        else adjust_setting(settings_cursor, 1);
                    }
                } else if (screen == ScreenState::Hub) {
                    if (ev.key.keysym.sym == SDLK_s) {
                        settings_return_to = ScreenState::Hub;
                        settings_cursor = 0;
                        screen = ScreenState::Settings;
                    }
                    if (ev.key.keysym.sym == SDLK_q) {
                        selected_primary = (selected_primary + 1) % static_cast<int>(chamberborn::WeaponId::Count);
                    }
                    if (ev.key.keysym.sym == SDLK_TAB) {
                        selected_secondary = (selected_secondary + 1) % static_cast<int>(chamberborn::WeaponId::Count);
                    }
                    if (ev.key.keysym.sym == SDLK_4 || ev.key.keysym.sym == SDLK_LEFT) {
                        if (chamberborn::buy_or_toggle_aspect(meta_save, static_cast<chamberborn::WeaponId>(selected_primary))) flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_5 || ev.key.keysym.sym == SDLK_RIGHT) {
                        if (chamberborn::buy_or_toggle_aspect(meta_save, static_cast<chamberborn::WeaponId>(selected_secondary))) flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_h) {
                        meta_save.heat_level = (meta_save.heat_level + 1) % 6;
                        flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_k) {
                        meta_save.equipped_keepsake = (meta_save.equipped_keepsake + 1) % static_cast<int>(chamberborn::KeepsakeId::Count);
                        flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_1) {
                        if (chamberborn::buy_foundry_upgrade(meta_save, 0)) flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_2) {
                        if (chamberborn::buy_foundry_upgrade(meta_save, 1)) flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_3) {
                        if (chamberborn::buy_foundry_upgrade(meta_save, 2)) flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE) {
                        screen = ScreenState::Playing;
                        paused = false;
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    }
                } else if (paused) {
                    if (ev.key.keysym.sym == SDLK_UP || ev.key.keysym.sym == SDLK_w) pause_cursor = (pause_cursor + 3) % 4;
                    if (ev.key.keysym.sym == SDLK_DOWN || ev.key.keysym.sym == SDLK_s) pause_cursor = (pause_cursor + 1) % 4;
                    if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE) {
                        if (pause_cursor == 0) paused = false;
                        else if (pause_cursor == 1) { settings_return_to = ScreenState::Playing; settings_cursor = 0; screen = ScreenState::Settings; }
                        else if (pause_cursor == 2) {
                            paused = false;
                            run_recorded = false;
                            world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                        static_cast<chamberborn::WeaponId>(selected_secondary),
                                        meta_save.heat_level);
                            world.apply_meta_upgrades(meta_save);
                        } else {
                            paused = false;
                            screen = ScreenState::Hub;
                        }
                    } else if (ev.key.keysym.sym == SDLK_r) {
                        paused = false;
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    } else if (ev.key.keysym.sym == SDLK_TAB) {
                        paused = false;
                        screen = ScreenState::Hub;
                    }
                } else if (world.phase == chamberborn::RunPhase::BoonDraft) {
                    if (ev.key.keysym.sym == SDLK_1) world.choose_draft_boon(0);
                    if (ev.key.keysym.sym == SDLK_2) world.choose_draft_boon(1);
                    if (ev.key.keysym.sym == SDLK_3) world.choose_draft_boon(2);
                } else if (world.phase == chamberborn::RunPhase::ShrineShop) {
                    if (ev.key.keysym.sym == SDLK_1) world.choose_shrine_option(0);
                    if (ev.key.keysym.sym == SDLK_2) world.choose_shrine_option(1);
                    if (ev.key.keysym.sym == SDLK_3) world.choose_shrine_option(2);
                } else if (world.phase == chamberborn::RunPhase::Victory) {
                    if (ev.key.keysym.sym == SDLK_TAB) {
                        screen = ScreenState::Hub;
                    }
                    if (ev.key.keysym.sym == SDLK_r) {
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    }
                    if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE) {
                        run_recorded = false;
                        world.enter_endless_spire();
                    }
                } else if (world.phase == chamberborn::RunPhase::GameOver) {
                    if (ev.key.keysym.sym == SDLK_TAB) {
                        screen = ScreenState::Hub;
                    }
                    if (ev.key.keysym.sym == SDLK_h) {
                        meta_save.heat_level = (meta_save.heat_level + 1) % 6;
                        flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_k) {
                        meta_save.equipped_keepsake = (meta_save.equipped_keepsake + 1) % static_cast<int>(chamberborn::KeepsakeId::Count);
                        flush_save();
                    }
                    if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE) {
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    }
                }
            }
            if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                if (screen == ScreenState::Title) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_UP) title_cursor = (title_cursor + 2) % 3;
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_DOWN) title_cursor = (title_cursor + 1) % 3;
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A ||
                        ev.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                        if (title_cursor == 0) screen = ScreenState::Hub;
                        else if (title_cursor == 1) { settings_return_to = ScreenState::Title; settings_cursor = 0; screen = ScreenState::Settings; }
                        else running = false;
                    }
                } else if (screen == ScreenState::Settings) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_UP) settings_cursor = (settings_cursor + 5) % 6;
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_DOWN) settings_cursor = (settings_cursor + 1) % 6;
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_LEFT) adjust_setting(settings_cursor, -1);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) adjust_setting(settings_cursor, 1);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A) {
                        if (settings_cursor == 5) screen = settings_return_to;
                        else adjust_setting(settings_cursor, 1);
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_B ||
                        ev.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                        screen = settings_return_to;
                    }
                } else if (screen == ScreenState::Hub) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_BACK) {
                        settings_return_to = ScreenState::Hub;
                        settings_cursor = 0;
                        screen = ScreenState::Settings;
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) {
                        selected_primary = (selected_primary + 1) % static_cast<int>(chamberborn::WeaponId::Count);
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_Y) {
                        selected_secondary = (selected_secondary + 1) % static_cast<int>(chamberborn::WeaponId::Count);
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_LEFT) {
                        if (chamberborn::buy_or_toggle_aspect(meta_save, static_cast<chamberborn::WeaponId>(selected_primary))) flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) {
                        if (chamberborn::buy_or_toggle_aspect(meta_save, static_cast<chamberborn::WeaponId>(selected_secondary))) flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_UP) {
                        meta_save.heat_level = (meta_save.heat_level + 1) % 6;
                        flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_DOWN) {
                        meta_save.equipped_keepsake = (meta_save.equipped_keepsake + 1) % static_cast<int>(chamberborn::KeepsakeId::Count);
                        flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_X) {
                        if (chamberborn::buy_foundry_upgrade(meta_save, 0)) flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_B) {
                        if (chamberborn::buy_foundry_upgrade(meta_save, 1)) flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) {
                        if (chamberborn::buy_foundry_upgrade(meta_save, 2)) flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A ||
                        ev.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                        screen = ScreenState::Playing;
                        paused = false;
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    }
                } else if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_START &&
                           world.phase == chamberborn::RunPhase::Combat) {
                    paused = !paused;
                    pause_cursor = 0;
                } else if (paused) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_UP) pause_cursor = (pause_cursor + 3) % 4;
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_DOWN) pause_cursor = (pause_cursor + 1) % 4;
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A) {
                        if (pause_cursor == 0) paused = false;
                        else if (pause_cursor == 1) { settings_return_to = ScreenState::Playing; settings_cursor = 0; screen = ScreenState::Settings; }
                        else if (pause_cursor == 2) {
                            paused = false;
                            run_recorded = false;
                            world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                        static_cast<chamberborn::WeaponId>(selected_secondary),
                                        meta_save.heat_level);
                            world.apply_meta_upgrades(meta_save);
                        } else {
                            paused = false;
                            screen = ScreenState::Hub;
                        }
                    } else if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_X) {
                        paused = false;
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    } else if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_Y) {
                        paused = false;
                        screen = ScreenState::Hub;
                    }
                } else if (world.phase == chamberborn::RunPhase::BoonDraft) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A) world.choose_draft_boon(0);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_X) world.choose_draft_boon(1);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_B) world.choose_draft_boon(2);
                } else if (world.phase == chamberborn::RunPhase::ShrineShop) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A) world.choose_shrine_option(0);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_X) world.choose_shrine_option(1);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_B) world.choose_shrine_option(2);
                } else if (world.phase == chamberborn::RunPhase::Victory) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_Y) {
                        screen = ScreenState::Hub;
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_X) {
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A ||
                        ev.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                        run_recorded = false;
                        world.enter_endless_spire();
                    }
                } else if (world.phase == chamberborn::RunPhase::GameOver) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_Y) {
                        screen = ScreenState::Hub;
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_UP) {
                        meta_save.heat_level = (meta_save.heat_level + 1) % 6;
                        flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_DPAD_DOWN) {
                        meta_save.equipped_keepsake = (meta_save.equipped_keepsake + 1) % static_cast<int>(chamberborn::KeepsakeId::Count);
                        flush_save();
                    }
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A ||
                        ev.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                        run_recorded = false;
                        world.reset(static_cast<chamberborn::WeaponId>(selected_primary),
                                    static_cast<chamberborn::WeaponId>(selected_secondary),
                                    meta_save.heat_level);
                        world.apply_meta_upgrades(meta_save);
                    }
                }
            }
        }

        const uint8_t* keys = SDL_GetKeyboardState(nullptr);
        if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) input.move_x -= 1.0f;
        if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) input.move_x += 1.0f;
        if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) input.move_y -= 1.0f;
        if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) input.move_y += 1.0f;

        int mx = 0, my = 0;
        uint32_t mbuttons = SDL_GetMouseState(&mx, &my);
        input.aim_x = static_cast<float>(mx) - world.player.x;
        input.aim_y = static_cast<float>(my - 64) - world.player.y;
        input.fire_held = (mbuttons & SDL_BUTTON(SDL_BUTTON_LEFT)) != 0;

        bool dodge_now = keys[SDL_SCANCODE_SPACE] != 0;
        bool bash_now = keys[SDL_SCANCODE_R] != 0 || (mbuttons & SDL_BUTTON(SDL_BUTTON_RIGHT)) != 0;
        bool blank_now = keys[SDL_SCANCODE_Q] != 0;
        bool swap_now = keys[SDL_SCANCODE_E] != 0;
        bool interact_now = keys[SDL_SCANCODE_F] != 0;

        if (pad) {
            auto norm_axis = [](int16_t v) -> float {
                float f = static_cast<float>(v) / 32767.0f;
                return (std::abs(f) < 0.18f) ? 0.0f : f;
            };
            float lx = norm_axis(SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX));
            float ly = norm_axis(SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY));
            if (std::abs(lx) > 0.0f || std::abs(ly) > 0.0f) {
                input.move_x = lx;
                input.move_y = ly;
            }
            float rx = norm_axis(SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_RIGHTX));
            float ry = norm_axis(SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_RIGHTY));
            if (std::sqrt(rx * rx + ry * ry) > 0.25f) {
                input.aim_x = rx;
                input.aim_y = ry;
            }
            if (SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 8000) input.fire_held = true;
            if (SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 8000) dodge_now = true;
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) bash_now = true;
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_LEFTSHOULDER)) blank_now = true;
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_Y)) swap_now = true;
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_A) &&
                world.phase == chamberborn::RunPhase::Combat) {
                interact_now = true;
            }
        }

        input.dodge_pressed = dodge_now && !prev_dodge;
        input.bash_or_reload_pressed = bash_now && !prev_bash;
        input.blank_pressed = blank_now && !prev_blank;
        input.swap_pressed = swap_now && !prev_swap;
        input.interact_pressed = interact_now && !prev_interact;
        prev_dodge = dodge_now;
        prev_bash = bash_now;
        prev_blank = blank_now;
        prev_swap = swap_now;
        prev_interact = interact_now;

        if (screen == ScreenState::Playing && !paused) {
            world.step(dt, input);
            if (world.room_index != last_banner_room) {
                last_banner_room = world.room_index;
                if (world.room_index == 1) { std::snprintf(banner_text, sizeof(banner_text), "BIOME I // BRASS CATACOMBS"); banner_timer = 1.6f; }
                else if (world.room_index == 6) { std::snprintf(banner_text, sizeof(banner_text), "BIOME II // GUNPOWDER FOUNDRY"); banner_timer = 1.6f; }
                else if (world.room_index == 11) { std::snprintf(banner_text, sizeof(banner_text), "BIOME III // CLOCKWORK VAULT"); banner_timer = 1.6f; }
                else if (world.room_index == 16) { std::snprintf(banner_text, sizeof(banner_text), "ENDLESS // CHAOS SPIRE"); banner_timer = 1.6f; }
                else if (world.room_index % 5 == 0) {
                    int bc = (world.room_index / 5) % 3;
                    const char* bn = (bc == 1) ? "BOSS // THE GRAND CALIBER"
                                   : (bc == 2) ? "BOSS // FURNACE WARDEN"
                                               : "BOSS // CHRONOS AUTOMATON";
                    std::snprintf(banner_text, sizeof(banner_text), "%s", bn);
                    banner_timer = 1.8f;
                }
            }
        }
        if (banner_timer > 0.0f) banner_timer = std::max(0.0f, banner_timer - dt);
        if (!run_recorded && (world.phase == chamberborn::RunPhase::Victory ||
                              world.phase == chamberborn::RunPhase::GameOver)) {
            run_recorded = true;
            meta_save.total_runs++;
            meta_save.total_kills += world.kills;
            meta_save.brass_casings += world.casings_earned;
            meta_save.best_room = std::max(meta_save.best_room, world.room_index);
            if (world.phase == chamberborn::RunPhase::Victory) meta_save.victories++;
            flush_save();
        }

        // Trigger Procedural SFX & VFX
        if (world.events.sfx_shoot) {
            audio.play_tone(320.0f, 110.0f, 0.06f, 0.14f, true);
            float ca = std::cos(world.player.aim_angle);
            float sa = std::sin(world.player.aim_angle);
            spawn_vfx(world.player.x + ca * 18.0f, world.player.y + sa * 18.0f, ca * 140.0f, sa * 140.0f, 0.10f, {255, 235, 130, 255});
            spawn_vfx(world.player.x, world.player.y, -sa * 70.0f, ca * 70.0f + 40.0f, 0.28f, {215, 175, 75, 255});
        }
        if (world.events.sfx_reload_ok) {
            audio.play_tone(660.0f, 1120.0f, 0.10f, 0.18f, false);
            trigger_rumble(0x3000, 0x5000, 35);
        }
        if (world.events.sfx_deflect) {
            audio.play_tone(920.0f, 1480.0f, 0.08f, 0.18f, false);
            trigger_rumble(0x6000, 0xA000, 60);
            for (int i = 0; i < 6; ++i) {
                float a = world.player.aim_angle + (static_cast<float>(i) - 2.5f) * 0.35f;
                spawn_vfx(world.player.x + std::cos(a) * 20.0f, world.player.y + std::sin(a) * 20.0f,
                          std::cos(a) * 210.0f, std::sin(a) * 210.0f, 0.18f, {130, 245, 255, 255});
            }
        }
        if (world.events.sfx_blank) {
            audio.play_tone(180.0f, 45.0f, 0.25f, 0.28f, true);
            trigger_rumble(0xC000, 0xFFFF, 160);
        }
        if (world.events.sfx_table_flip) audio.play_tone(160.0f, 80.0f, 0.09f, 0.18f, true);
        if (world.events.sfx_hurt) {
            audio.play_tone(140.0f, 60.0f, 0.14f, 0.25f, true);
            trigger_rumble(0xA000, 0x8000, 120);
        }
        if (world.events.sfx_urn_break) audio.play_tone(420.0f, 210.0f, 0.07f, 0.15f, true);

        int bgm_mode = 0;
        if (screen == ScreenState::Playing) {
            bgm_mode = 1;
            for (const auto& e : world.enemies) {
                if (e.active && (e.kind == chamberborn::EnemyKind::GrandCaliberBoss ||
                                 e.kind == chamberborn::EnemyKind::FurnaceWardenBoss ||
                                 e.kind == chamberborn::EnemyKind::ChronosAutomatonBoss)) {
                    bgm_mode = 2;
                    break;
                }
            }
        }
        audio.update_bgm(bgm_mode, paused);

        for (auto& p : particles) {
            if (!p.active) continue;
            p.life -= dt;
            if (p.life <= 0.0f) { p.active = false; continue; }
            p.x += p.vx * dt;
            p.y += p.vy * dt;
        }

        int shake_x = 0;
        int shake_y = 0;
        if (world.shake_timer > 0.0f) {
            int amp = static_cast<int>(world.shake_intensity);
            if (amp > 0) {
                shake_x = static_cast<int>((now * 17u) % static_cast<uint32_t>(amp * 2 + 1)) - amp;
                shake_y = static_cast<int>((now * 31u) % static_cast<uint32_t>(amp * 2 + 1)) - amp;
            }
        }

        if (screen == ScreenState::Title) {
            SDL_SetRenderDrawColor(renderer, 14, 12, 20, 255);
            SDL_RenderClear(renderer);
            draw_text(renderer, "CHAMBERBORN", 265, 110, 5, {245, 205, 95, 255});
            draw_text(renderer, "TWIN-STICK BULLET-HELL ROGUELITE   V1.0", 205, 175, 2, {180, 225, 255, 255});

            const char* items[3] = {"ENTER FOUNDRY HUB", "SETTINGS", "QUIT"};
            for (int i = 0; i < 3; ++i) {
                bool sel = (title_cursor == i);
                SDL_Color col = sel ? SDL_Color{255, 230, 120, 255} : SDL_Color{180, 185, 200, 255};
                char tbuf[64];
                std::snprintf(tbuf, sizeof(tbuf), "%s %s", sel ? ">" : " ", items[i]);
                draw_text(renderer, tbuf, 320, 275 + i * 48, 3, col);
            }

            draw_text(renderer, "[UP/DN] SELECT   [A/ENTER] CONFIRM", 250, 485, 2, {140, 210, 180, 255});
            SDL_RenderPresent(renderer);
            continue;
        }

        if (screen == ScreenState::Settings) {
            SDL_SetRenderDrawColor(renderer, 16, 14, 24, 255);
            SDL_RenderClear(renderer);
            draw_text(renderer, "CHAMBERBORN // SETTINGS", 250, 64, 3, {245, 210, 110, 255});

            char sbuf[96];
            const char* labels[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, "BACK"};
            char row0[64], row1[64], row2[64], row3[64], row4[64];
            std::snprintf(row0, sizeof(row0), "SFX VOLUME:    < %3d%% >", meta_save.sfx_volume);
            std::snprintf(row1, sizeof(row1), "BGM VOLUME:    < %3d%% >", meta_save.bgm_volume);
            std::snprintf(row2, sizeof(row2), "SCREEN SHAKE:  < %s >", meta_save.screen_shake ? "ON " : "OFF");
            std::snprintf(row3, sizeof(row3), "AIM ASSIST:    < %s >", meta_save.aim_assist ? "ON " : "OFF");
            std::snprintf(row4, sizeof(row4), "FULLSCREEN:    < %s >", meta_save.fullscreen ? "ON " : "OFF");
            labels[0] = row0; labels[1] = row1; labels[2] = row2; labels[3] = row3; labels[4] = row4;

            for (int i = 0; i < 6; ++i) {
                bool sel = (settings_cursor == i);
                SDL_Color col = sel ? SDL_Color{255, 230, 120, 255} : SDL_Color{185, 195, 215, 255};
                std::snprintf(sbuf, sizeof(sbuf), "%s %s", sel ? ">" : " ", labels[i]);
                draw_text(renderer, sbuf, 230, 155 + i * 48, 2, col);
            }

            draw_text(renderer, "[L/R] ADJUST   [A/ENTER] TOGGLE   [B/ESC] BACK", 170, 495, 2, {140, 210, 180, 255});
            SDL_RenderPresent(renderer);
            continue;
        }

        if (screen == ScreenState::Hub) {
            SDL_SetRenderDrawColor(renderer, 18, 16, 24, 255);
            SDL_RenderClear(renderer);
            char hbuf[160];
            draw_text(renderer, "CHAMBERBORN // CASING FOUNDRY HUB", 160, 48, 3, {245, 210, 110, 255});
            std::snprintf(hbuf, sizeof(hbuf), "BRASS CASINGS: %d   BEST ROOM: %d/15   VICTORIES: %d",
                          meta_save.brass_casings, meta_save.best_room, meta_save.victories);
            draw_text(renderer, hbuf, 160, 110, 2, {180, 230, 255, 255});

            auto p_id = static_cast<chamberborn::WeaponId>(selected_primary);
            auto s_id = static_cast<chamberborn::WeaponId>(selected_secondary);
            auto p_asp = chamberborn::is_aspect_selected(meta_save, p_id) ? chamberborn::AspectId::Awakened : chamberborn::AspectId::Standard;
            auto s_asp = chamberborn::is_aspect_selected(meta_save, s_id) ? chamberborn::AspectId::Awakened : chamberborn::AspectId::Standard;

            std::snprintf(hbuf, sizeof(hbuf), "[Q/LB] PRIMARY: %s (%s)",
                          chamberborn::get_weapon_spec(p_id).name,
                          chamberborn::get_aspect_name(p_id, p_asp));
            draw_text(renderer, hbuf, 120, 155, 2, {255, 235, 160, 255});
            std::snprintf(hbuf, sizeof(hbuf), "[4/DPAD-L] PRIMARY ASPECT: %s",
                          chamberborn::is_aspect_unlocked(meta_save, p_id) ? "TOGGLE" : "UNLOCK (30C)");
            draw_text(renderer, hbuf, 140, 182, 2, {160, 240, 200, 255});

            std::snprintf(hbuf, sizeof(hbuf), "[TAB/Y] SIDEARM: %s (%s)",
                          chamberborn::get_weapon_spec(s_id).name,
                          chamberborn::get_aspect_name(s_id, s_asp));
            draw_text(renderer, hbuf, 120, 215, 2, {255, 235, 160, 255});
            std::snprintf(hbuf, sizeof(hbuf), "[5/DPAD-R] SIDEARM ASPECT: %s",
                          chamberborn::is_aspect_unlocked(meta_save, s_id) ? "TOGGLE" : "UNLOCK (30C)");
            draw_text(renderer, hbuf, 140, 242, 2, {160, 240, 200, 255});

            std::snprintf(hbuf, sizeof(hbuf), "[H/DPAD-UP] PACT OF CALIBER HEAT: %d / 5", meta_save.heat_level);
            draw_text(renderer, hbuf, 120, 272, 2, {255, 140, 90, 255});

            auto ks_id = static_cast<chamberborn::KeepsakeId>(
                std::clamp(meta_save.equipped_keepsake, 0, static_cast<int>(chamberborn::KeepsakeId::Count) - 1));
            std::snprintf(hbuf, sizeof(hbuf), "[K/DPAD-DN] KEEPSAKE: %s", chamberborn::get_keepsake_name(ks_id));
            draw_text(renderer, hbuf, 120, 300, 2, {255, 215, 95, 255});

            draw_text(renderer, "FOUNDRY UPGRADES:", 120, 338, 2, {220, 190, 120, 255});
            std::snprintf(hbuf, sizeof(hbuf), "[1/X] VITALITY (%d/3) +15 MAX HP - %d CASINGS",
                          meta_save.vitality_rank, chamberborn::upgrade_cost(0, meta_save.vitality_rank));
            draw_text(renderer, hbuf, 140, 368, 2, {130, 255, 170, 255});
            std::snprintf(hbuf, sizeof(hbuf), "[2/B] PLATING  (%d/2) +1 ARMOR  - %d CASINGS",
                          meta_save.armor_rank, chamberborn::upgrade_cost(1, meta_save.armor_rank));
            draw_text(renderer, hbuf, 140, 398, 2, {130, 220, 255, 255});
            std::snprintf(hbuf, sizeof(hbuf), "[3/RB] RESONATOR (%d/2) +1 BLANK  - %d CASINGS",
                          meta_save.blank_rank, chamberborn::upgrade_cost(2, meta_save.blank_rank));
            draw_text(renderer, hbuf, 140, 428, 2, {210, 170, 255, 255});

            draw_text(renderer, "PRESS [ENTER / A / START] TO DESCEND   [S/BACK] SETTINGS", 110, 495, 2, {255, 220, 110, 255});
            SDL_RenderPresent(renderer);
            continue;
        }

        SDL_SetRenderDrawColor(renderer, 18, 16, 24, 255);
        SDL_RenderClear(renderer);

        // HUD Strip
        SDL_SetRenderDrawColor(renderer, 28, 24, 38, 255);
        SDL_Rect hud_bg{0, 0, static_cast<int>(chamberborn::kArenaWidth), 64};
        SDL_RenderFillRect(renderer, &hud_bg);

        char buf[128];
        std::snprintf(buf, sizeof(buf), "HP:%d  ARM:%d  BLANKS:%d",
                      world.player.hp, world.player.armor, world.player.blanks);
        draw_text(renderer, buf, 16, 14, 2, {245, 220, 140, 255});

        const auto& w = world.current_weapon();
        const auto& spec = chamberborn::get_weapon_spec(w.id);
        std::snprintf(buf, sizeof(buf), "%s  [%d/%d]%s",
                      spec.name, w.ammo, chamberborn::GameWorld::effective_mag_size(w), w.reloading ? " RELOAD!" : "");
        draw_text(renderer, buf, 16, 38, 2, {180, 230, 255, 255});

        const char* biome_name = "CATACOMB";
        if (world.current_biome() == chamberborn::BiomeId::GunpowderFoundry) biome_name = "FOUNDRY";
        else if (world.current_biome() == chamberborn::BiomeId::ClockworkVault) biome_name = "VAULT";
        if (world.endless_mode) {
            std::snprintf(buf, sizeof(buf), "SPIRE-%s R%d  H:%d  C:%d",
                          biome_name, world.room_index, world.heat_level,
                          meta_save.brass_casings + world.casings_earned);
        } else {
            std::snprintf(buf, sizeof(buf), "%s %d/%d  H:%d  C:%d",
                          biome_name, world.room_index, world.total_rooms, world.heat_level,
                          meta_save.brass_casings + world.casings_earned);
        }
        draw_text(renderer, buf, 500, 14, 2, {220, 190, 120, 255});

        auto patron_tag = [](chamberborn::PatronId p) -> const char* {
            switch (p) {
                case chamberborn::PatronId::Pyre: return "PYR";
                case chamberborn::PatronId::Miasma: return "MIA";
                case chamberborn::PatronId::Keraunos: return "KER";
                case chamberborn::PatronId::Aegis9: return "AEG";
                case chamberborn::PatronId::Kronik: return "KRN";
                default: return "---";
            }
        };
        bool duo = world.has_duo_acid_rain() || world.has_duo_molten_mirror() ||
                   world.has_duo_overclocked() || world.has_duo_volt_venom() ||
                   world.has_duo_chrono_forge() || world.has_duo_iron_tempest();
        std::snprintf(buf, sizeof(buf), "BOONS[%s %s %s %s]%s",
                      patron_tag(world.player.boons[0]), patron_tag(world.player.boons[1]),
                      patron_tag(world.player.boons[2]), patron_tag(world.player.boons[3]),
                      duo ? " DUO!" : "");
        draw_text(renderer, buf, 500, 38, 2, duo ? SDL_Color{120, 255, 190, 255} : SDL_Color{170, 200, 230, 255});

        // Arena
        const int y_off = 64 + shake_y;
        const int x_off = shake_x;
        bool foundry = (world.current_biome() == chamberborn::BiomeId::GunpowderFoundry);
        bool vault = (world.current_biome() == chamberborn::BiomeId::ClockworkVault);
        SDL_SetRenderDrawColor(renderer,
                               vault ? 24 : (foundry ? 46 : 34),
                               vault ? 32 : (foundry ? 26 : 30),
                               vault ? 50 : (foundry ? 24 : 42), 255);
        SDL_Rect arena_rect{
            x_off + static_cast<int>(chamberborn::kWallMargin),
            y_off + static_cast<int>(chamberborn::kWallMargin),
            static_cast<int>(chamberborn::kArenaWidth - 2.0f * chamberborn::kWallMargin),
            static_cast<int>(chamberborn::kArenaHeight - 2.0f * chamberborn::kWallMargin)};
        SDL_RenderFillRect(renderer, &arena_rect);

        SDL_SetRenderDrawColor(renderer,
                               vault ? 110 : (foundry ? 225 : 165),
                               vault ? 185 : (foundry ? 95 : 125),
                               vault ? 235 : (foundry ? 45 : 65), 255);
        SDL_RenderDrawRect(renderer, &arena_rect);

        // Destructible Brass Urns
        for (const auto& u : world.urns) {
            if (!u.active) continue;
            SDL_SetRenderDrawColor(renderer, 195, 150, 60, 255);
            draw_circle(renderer, x_off + static_cast<int>(u.x), y_off + static_cast<int>(u.y),
                        static_cast<int>(u.radius));
            SDL_SetRenderDrawColor(renderer, 250, 215, 120, 255);
            draw_ring(renderer, x_off + static_cast<int>(u.x), y_off + static_cast<int>(u.y),
                      static_cast<int>(u.radius));
        }

        // Cover Tables
        for (const auto& t : world.tables) {
            if (!t.active) continue;
            SDL_Rect tr{
                x_off + static_cast<int>(t.x - t.half_w),
                y_off + static_cast<int>(t.y - t.half_h),
                static_cast<int>(t.half_w * 2.0f),
                static_cast<int>(t.half_h * 2.0f)};
            if (t.state == chamberborn::TableState::Unflipped) {
                SDL_SetRenderDrawColor(renderer, 110, 78, 48, 255);
                SDL_RenderFillRect(renderer, &tr);
                SDL_SetRenderDrawColor(renderer, 175, 135, 80, 255);
                SDL_RenderDrawRect(renderer, &tr);
            } else if (t.state == chamberborn::TableState::Flipped) {
                SDL_SetRenderDrawColor(renderer, 160, 125, 70, 255);
                SDL_RenderFillRect(renderer, &tr);
                SDL_SetRenderDrawColor(renderer, 250, 220, 140, 255);
                SDL_RenderDrawRect(renderer, &tr);
            }
        }

        // Hazards
        for (const auto& h : world.hazards) {
            if (!h.active) continue;
            SDL_SetRenderDrawColor(renderer, 230, 95, 30, 180);
            draw_circle(renderer, x_off + static_cast<int>(h.x), y_off + static_cast<int>(h.y),
                        static_cast<int>(h.radius));
        }

        // Soul Blank shockwave ring
        if (world.blank_flash_timer > 0.0f) {
            float prog = 1.0f - (world.blank_flash_timer / 0.28f);
            SDL_SetRenderDrawColor(renderer, 140, 240, 255, 255);
            draw_ring(renderer, x_off + static_cast<int>(world.player.x),
                      y_off + static_cast<int>(world.player.y),
                      static_cast<int>(30.0f + prog * 360.0f));
        }

        // Enemies + Sniper Laser + HP Bars
        for (const auto& e : world.enemies) {
            if (!e.active) continue;
            if (e.kind == chamberborn::EnemyKind::SniperLantern && e.fire_timer < 1.1f && e.stasis_timer <= 0.0f) {
                SDL_SetRenderDrawColor(renderer, 255, 45, 75, 200);
                SDL_RenderDrawLine(renderer,
                                   x_off + static_cast<int>(e.x), y_off + static_cast<int>(e.y),
                                   x_off + static_cast<int>(world.player.x), y_off + static_cast<int>(world.player.y));
            }
            SDL_Color ec{210, 70, 70, 255};
            if (e.kind == chamberborn::EnemyKind::ShotgunDeacon) ec = {200, 120, 50, 255};
            if (e.kind == chamberborn::EnemyKind::BouncerCog) ec = {180, 160, 70, 255};
            if (e.kind == chamberborn::EnemyKind::SniperLantern) ec = {200, 60, 190, 255};
            if (e.kind == chamberborn::EnemyKind::GrandCaliberBoss) ec = {240, 190, 60, 255};
            if (e.kind == chamberborn::EnemyKind::CrucibleBrute) ec = {195, 85, 40, 255};
            if (e.hit_flash > 0.0f) ec = {255, 250, 210, 255};
            if (e.kind == chamberborn::EnemyKind::FuseImp) ec = {255, 200, 65, 255};
            if (e.kind == chamberborn::EnemyKind::FurnaceWardenBoss) ec = {255, 95, 35, 255};
            if (e.kind == chamberborn::EnemyKind::PendulumKnight) ec = {120, 175, 235, 255};
            if (e.kind == chamberborn::EnemyKind::PrismTurret) ec = {180, 110, 255, 255};
            if (e.kind == chamberborn::EnemyKind::ChronosAutomatonBoss) ec = {130, 230, 255, 255};
            if (e.stasis_timer > 0.0f) ec = {120, 210, 255, 255};
            else if (e.poison_timer > 0.0f) ec = {110, 220, 90, 255};
            else if (e.burn_timer > 0.0f) ec = {255, 130, 45, 255};

            if (e.is_elite) {
                SDL_SetRenderDrawColor(renderer, 255, 215, 70, 255);
                draw_ring(renderer, x_off + static_cast<int>(e.x), y_off + static_cast<int>(e.y),
                          static_cast<int>(e.radius) + 4);
                draw_ring(renderer, x_off + static_cast<int>(e.x), y_off + static_cast<int>(e.y),
                          static_cast<int>(e.radius) + 6);
            }
            SDL_SetRenderDrawColor(renderer, ec.r, ec.g, ec.b, ec.a);
            draw_circle(renderer, x_off + static_cast<int>(e.x), y_off + static_cast<int>(e.y),
                        static_cast<int>(e.radius));

            // HP bar
            int bw = static_cast<int>(e.radius * 2.0f);
            int bx = x_off + static_cast<int>(e.x - e.radius);
            int by = y_off + static_cast<int>(e.y - e.radius - 8);
            SDL_SetRenderDrawColor(renderer, 40, 20, 20, 255);
            SDL_Rect bg{bx, by, bw, 4};
            SDL_RenderFillRect(renderer, &bg);
            SDL_SetRenderDrawColor(renderer, 230, 70, 70, 255);
            SDL_Rect fg{bx, by, std::max(1, static_cast<int>(bw * (e.hp / e.max_hp))), 4};
            SDL_RenderFillRect(renderer, &fg);
        }

        // Player
        SDL_Color pc = (world.player.dodge_timer > 0.0f)
                           ? SDL_Color{120, 240, 255, 255}
                           : SDL_Color{90, 210, 150, 255};
        SDL_SetRenderDrawColor(renderer, pc.r, pc.g, pc.b, pc.a);
        draw_circle(renderer, x_off + static_cast<int>(world.player.x),
                    y_off + static_cast<int>(world.player.y),
                    static_cast<int>(world.player.radius));

        // Gun-Bash Arc
        if (world.player.bash_timer > 0.0f) {
            SDL_SetRenderDrawColor(renderer, 140, 245, 255, 255);
            int bcx = x_off + static_cast<int>(world.player.x + std::cos(world.player.aim_angle) * 28.0f);
            int bcy = y_off + static_cast<int>(world.player.y + std::sin(world.player.aim_angle) * 28.0f);
            draw_ring(renderer, bcx, bcy, 36);
        }

        // Active Reload Bar above player
        if (w.reloading) {
            float prog = std::clamp(1.0f - (w.reload_timer / spec.reload_time), 0.0f, 1.0f);
            int bar_w = 48;
            int bar_x = x_off + static_cast<int>(world.player.x) - bar_w / 2;
            int bar_y = y_off + static_cast<int>(world.player.y) - 28;
            SDL_SetRenderDrawColor(renderer, 30, 30, 40, 255);
            SDL_Rect rbg{bar_x, bar_y, bar_w, 6};
            SDL_RenderFillRect(renderer, &rbg);
            // Sweet spot bracket (45% - 78%)
            SDL_SetRenderDrawColor(renderer, 255, 215, 70, 255);
            SDL_Rect sweet{bar_x + static_cast<int>(bar_w * 0.45f), bar_y,
                           static_cast<int>(bar_w * 0.33f), 6};
            SDL_RenderFillRect(renderer, &sweet);
            // Cursor
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_Rect cur{bar_x + static_cast<int>(bar_w * prog) - 1, bar_y - 2, 3, 10};
            SDL_RenderFillRect(renderer, &cur);
        }

        // Aim line
        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
        SDL_RenderDrawLine(
            renderer,
            x_off + static_cast<int>(world.player.x),
            y_off + static_cast<int>(world.player.y),
            x_off + static_cast<int>(world.player.x + std::cos(world.player.aim_angle) * 28.0f),
            y_off + static_cast<int>(world.player.y + std::sin(world.player.aim_angle) * 28.0f));

        // Bullets
        for (const auto& b : world.bullets) {
            if (!b.active) continue;
            if (b.from_player) {
                if (b.reflected) SDL_SetRenderDrawColor(renderer, 120, 245, 255, 255);
                else if (b.burning) SDL_SetRenderDrawColor(renderer, 255, 145, 45, 255);
                else SDL_SetRenderDrawColor(renderer, 255, 240, 120, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 70, 95, 255);
            }
            draw_circle(renderer, x_off + static_cast<int>(b.x), y_off + static_cast<int>(b.y),
                        static_cast<int>(b.radius));
        }

        // VFX Particles
        for (const auto& p : particles) {
            if (!p.active) continue;
            SDL_SetRenderDrawColor(renderer, p.col.r, p.col.g, p.col.b, 255);
            SDL_Rect pr{x_off + static_cast<int>(p.x) - 2, y_off + static_cast<int>(p.y) - 2, 4, 4};
            SDL_RenderFillRect(renderer, &pr);
        }

        // Biome / Boss Intro Banner
        if (banner_timer > 0.0f && world.phase == chamberborn::RunPhase::Combat && !paused) {
            SDL_SetRenderDrawColor(renderer, 14, 12, 22, 210);
            SDL_Rect br{220, 114, 520, 34};
            SDL_RenderFillRect(renderer, &br);
            SDL_SetRenderDrawColor(renderer, 245, 205, 95, 255);
            SDL_RenderDrawRect(renderer, &br);
            draw_text(renderer, banner_text, 255, 123, 2, {255, 225, 130, 255});
        }

        // Boss Health Bar (top of arena)
        for (const auto& e : world.enemies) {
            if (!e.active) continue;
            if (e.kind == chamberborn::EnemyKind::GrandCaliberBoss ||
                e.kind == chamberborn::EnemyKind::FurnaceWardenBoss ||
                e.kind == chamberborn::EnemyKind::ChronosAutomatonBoss) {
                const char* boss_name = "GRAND CALIBER";
                if (e.kind == chamberborn::EnemyKind::FurnaceWardenBoss) boss_name = "FURNACE WARDEN";
                else if (e.kind == chamberborn::EnemyKind::ChronosAutomatonBoss) boss_name = "CHRONOS AUTOMATON";
                draw_text(renderer, boss_name, 340, 72, 2, {255, 210, 120, 255});
                SDL_SetRenderDrawColor(renderer, 40, 20, 28, 220);
                SDL_Rect bar_bg{240, 92, 480, 14};
                SDL_RenderFillRect(renderer, &bar_bg);
                float ratio = std::max(0.0f, std::min(1.0f, e.hp / std::max(1.0f, e.max_hp)));
                SDL_SetRenderDrawColor(renderer, 235, 70, 90, 255);
                SDL_Rect bar_fill{242, 94, static_cast<int>(476.0f * ratio), 10};
                SDL_RenderFillRect(renderer, &bar_fill);
                break;
            }
        }

        // Overlays
        if (paused) {
            SDL_SetRenderDrawColor(renderer, 12, 10, 20, 225);
            SDL_Rect ov{200, 150, 560, 295};
            SDL_RenderFillRect(renderer, &ov);
            draw_text(renderer, "PAUSED", 415, 175, 3, {255, 220, 110, 255});
            const char* pitems[4] = {
                "RESUME",
                "SETTINGS",
                "RESTART RUN [X/R]",
                "FOUNDRY HUB [Y/TAB]"
            };
            for (int i = 0; i < 4; ++i) {
                bool sel = (pause_cursor == i);
                char pbuf[64];
                std::snprintf(pbuf, sizeof(pbuf), "%s %s", sel ? ">" : " ", pitems[i]);
                draw_text(renderer, pbuf, 275, 240 + i * 40, 2,
                          sel ? SDL_Color{255, 235, 130, 255} : SDL_Color{170, 215, 240, 255});
            }
        } else if (world.phase == chamberborn::RunPhase::BoonDraft) {
            SDL_SetRenderDrawColor(renderer, 12, 10, 20, 220);
            SDL_Rect ov{120, 130, 720, 340};
            SDL_RenderFillRect(renderer, &ov);
            draw_text(renderer, "CHAMBER CLEARED! CHOOSE A PATRON BOON", 180, 155, 2, {255, 220, 110, 255});
            for (int i = 0; i < 3; ++i) {
                const auto& c = world.draft_choices[static_cast<size_t>(i)];
                int row_y = 215 + i * 75;
                std::snprintf(buf, sizeof(buf), "[%d] %s", i + 1, c.name);
                draw_text(renderer, buf, 160, row_y, 2, {130, 230, 255, 255});
                draw_text(renderer, c.desc, 180, row_y + 24, 2, {220, 220, 220, 255});
            }
        } else if (world.phase == chamberborn::RunPhase::ShrineShop) {
            SDL_SetRenderDrawColor(renderer, 12, 10, 20, 225);
            SDL_Rect ov{120, 130, 720, 340};
            SDL_RenderFillRect(renderer, &ov);
            std::snprintf(buf, sizeof(buf), "BIOME SHRINE & ARMORY (CASINGS: %d)", world.casings_earned);
            draw_text(renderer, buf, 180, 155, 2, {255, 220, 110, 255});
            draw_text(renderer, "[1/A] REPAIR PLATING (+35 HP, +1 ARMOR) - 15 CASINGS", 160, 225, 2, {130, 255, 170, 255});
            draw_text(renderer, "[2/X] SOUL RESONATOR (+2 BLANKS) - 12 CASINGS", 160, 285, 2, {130, 220, 255, 255});
            draw_text(renderer, "[3/B] CLAIM PATRON BOON & DESCEND (FREE)", 160, 345, 2, {255, 210, 120, 255});
        } else if (world.phase == chamberborn::RunPhase::Victory ||
                   world.phase == chamberborn::RunPhase::GameOver) {
            bool vic = (world.phase == chamberborn::RunPhase::Victory);
            SDL_SetRenderDrawColor(renderer, 12, 10, 20, 230);
            SDL_Rect ov{110, 125, 740, 350};
            SDL_RenderFillRect(renderer, &ov);
            SDL_SetRenderDrawColor(renderer, vic ? 120 : 235, vic ? 255 : 95, vic ? 160 : 95, 255);
            SDL_RenderDrawRect(renderer, &ov);

            draw_text(renderer, vic ? "VICTORY! VAULT CLEARED!" : "SLAIN IN THE ARMORY",
                      vic ? 295 : 325, 145, 2,
                      vic ? SDL_Color{120, 255, 160, 255} : SDL_Color{255, 105, 105, 255});

            int total_sec = static_cast<int>(world.run_time_sec);
            std::snprintf(buf, sizeof(buf), "ROOM %d/%d%s   TIME %02d:%02d   CASINGS +%d",
                          world.room_index, world.total_rooms,
                          world.endless_mode ? " (ENDLESS)" : "",
                          total_sec / 60, total_sec % 60, world.casings_earned);
            draw_text(renderer, buf, 145, 195, 2, {245, 220, 140, 255});

            std::snprintf(buf, sizeof(buf), "KILLS: %d (%d ELITES)   DAMAGE: %d",
                          world.kills, world.elites_slain, static_cast<int>(world.damage_dealt));
            draw_text(renderer, buf, 145, 235, 2, {180, 230, 255, 255});

            std::snprintf(buf, sizeof(buf), "RELOADS:%d  REFLECT:%d  ARCS:%d  TABLES:%d",
                          world.active_reloads, world.reflected_count,
                          world.lightning_arcs, world.flipped_tables);
            draw_text(renderer, buf, 145, 275, 2, {160, 240, 200, 255});

            std::snprintf(buf, sizeof(buf), "KEEPSAKE: %s",
                          chamberborn::get_keepsake_name(world.player.keepsake));
            draw_text(renderer, buf, 145, 315, 2, {255, 215, 95, 255});

            if (vic) {
                draw_text(renderer, "[ENTER/A] ENDLESS SPIRE (R16+)  [R/X] RETRY  [TAB/Y] HUB",
                          125, 395, 2, {255, 220, 120, 255});
            } else {
                std::snprintf(buf, sizeof(buf), "[ENTER/A] RETRY  [H/DPAD-UP] HEAT:%d  [TAB/Y] HUB",
                              meta_save.heat_level);
                draw_text(renderer, buf, 145, 395, 2, {255, 220, 120, 255});
            }
        }

        SDL_RenderPresent(renderer);
    }

    audio.shutdown();
    if (pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
