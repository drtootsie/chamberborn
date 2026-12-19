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

} // namespace

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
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

    SDL_GameController* pad = nullptr;
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (SDL_IsGameController(i)) {
            pad = SDL_GameControllerOpen(i);
            break;
        }
    }

    chamberborn::GameWorld world;
    bool running = true;
    uint32_t prev_ticks = SDL_GetTicks();
    bool prev_dodge = false;
    bool prev_bash = false;
    bool prev_blank = false;
    bool prev_swap = false;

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
                if (ev.key.keysym.sym == SDLK_ESCAPE) running = false;
                if (world.phase == chamberborn::RunPhase::BoonDraft) {
                    if (ev.key.keysym.sym == SDLK_1) world.choose_draft_boon(0);
                    if (ev.key.keysym.sym == SDLK_2) world.choose_draft_boon(1);
                    if (ev.key.keysym.sym == SDLK_3) world.choose_draft_boon(2);
                } else if (world.phase == chamberborn::RunPhase::Victory ||
                           world.phase == chamberborn::RunPhase::GameOver) {
                    if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_SPACE) {
                        world.reset(chamberborn::WeaponId::RevolverOfAsh,
                                    chamberborn::WeaponId::TheBeeHive);
                    }
                }
            }
            if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                if (world.phase == chamberborn::RunPhase::BoonDraft) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A) world.choose_draft_boon(0);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_X) world.choose_draft_boon(1);
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_B) world.choose_draft_boon(2);
                } else if (world.phase == chamberborn::RunPhase::Victory ||
                           world.phase == chamberborn::RunPhase::GameOver) {
                    if (ev.cbutton.button == SDL_CONTROLLER_BUTTON_A ||
                        ev.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                        world.reset(chamberborn::WeaponId::RevolverOfAsh,
                                    chamberborn::WeaponId::TheBeeHive);
                    }
                }
            }
        }

        // Keyboard + Mouse fallback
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

        // Gamepad-First (Zero L3/R3)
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
            if (SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 8000) {
                input.fire_held = true;
            }
            if (SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 8000) {
                dodge_now = true;
            }
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) {
                bash_now = true;
            }
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_LEFTSHOULDER)) {
                blank_now = true;
            }
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_Y)) {
                swap_now = true;
            }
        }

        input.dodge_pressed = dodge_now && !prev_dodge;
        input.bash_or_reload_pressed = bash_now && !prev_bash;
        input.blank_pressed = blank_now && !prev_blank;
        input.swap_pressed = swap_now && !prev_swap;
        prev_dodge = dodge_now;
        prev_bash = bash_now;
        prev_blank = blank_now;
        prev_swap = swap_now;

        world.step(dt, input);

        // Render
        SDL_SetRenderDrawColor(renderer, 18, 16, 24, 255);
        SDL_RenderClear(renderer);

        // HUD Strip (top 64px)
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
                      spec.name, w.ammo, spec.mag_size, w.reloading ? " RELOAD!" : "");
        draw_text(renderer, buf, 16, 38, 2, {180, 230, 255, 255});

        std::snprintf(buf, sizeof(buf), "CHAMBER %d/%d  KILLS:%d",
                      world.room_index, world.total_rooms, world.kills);
        draw_text(renderer, buf, 620, 14, 2, {220, 190, 120, 255});

        // Arena floor + Brass walls
        const int y_off = 64;
        SDL_SetRenderDrawColor(renderer, 34, 30, 42, 255);
        SDL_Rect arena_rect{
            static_cast<int>(chamberborn::kWallMargin),
            y_off + static_cast<int>(chamberborn::kWallMargin),
            static_cast<int>(chamberborn::kArenaWidth - 2.0f * chamberborn::kWallMargin),
            static_cast<int>(chamberborn::kArenaHeight - 2.0f * chamberborn::kWallMargin)};
        SDL_RenderFillRect(renderer, &arena_rect);

        SDL_SetRenderDrawColor(renderer, 165, 125, 65, 255);
        SDL_RenderDrawRect(renderer, &arena_rect);

        // Hazards
        for (const auto& h : world.hazards) {
            if (!h.active) continue;
            SDL_SetRenderDrawColor(renderer, 230, 95, 30, 180);
            draw_circle(renderer, static_cast<int>(h.x), y_off + static_cast<int>(h.y),
                        static_cast<int>(h.radius));
        }

        // Enemies
        for (const auto& e : world.enemies) {
            if (!e.active) continue;
            SDL_Color ec{210, 70, 70, 255};
            if (e.kind == chamberborn::EnemyKind::ShotgunDeacon) ec = {200, 120, 50, 255};
            if (e.kind == chamberborn::EnemyKind::BouncerCog) ec = {180, 160, 70, 255};
            if (e.kind == chamberborn::EnemyKind::SniperLantern) ec = {200, 60, 190, 255};
            if (e.kind == chamberborn::EnemyKind::GrandCaliberBoss) ec = {240, 190, 60, 255};
            SDL_SetRenderDrawColor(renderer, ec.r, ec.g, ec.b, ec.a);
            draw_circle(renderer, static_cast<int>(e.x), y_off + static_cast<int>(e.y),
                        static_cast<int>(e.radius));
        }

        // Player
        SDL_Color pc = (world.player.dodge_timer > 0.0f)
                           ? SDL_Color{120, 240, 255, 255}
                           : SDL_Color{90, 210, 150, 255};
        SDL_SetRenderDrawColor(renderer, pc.r, pc.g, pc.b, pc.a);
        draw_circle(renderer, static_cast<int>(world.player.x),
                    y_off + static_cast<int>(world.player.y),
                    static_cast<int>(world.player.radius));

        // Aim line
        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
        SDL_RenderDrawLine(
            renderer,
            static_cast<int>(world.player.x),
            y_off + static_cast<int>(world.player.y),
            static_cast<int>(world.player.x + std::cos(world.player.aim_angle) * 28.0f),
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
            draw_circle(renderer, static_cast<int>(b.x), y_off + static_cast<int>(b.y),
                        static_cast<int>(b.radius));
        }

        // Boon Draft Overlay
        if (world.phase == chamberborn::RunPhase::BoonDraft) {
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
        } else if (world.phase == chamberborn::RunPhase::Victory) {
            draw_text(renderer, "VICTORY! GRAND CALIBER DEFEATED! (PRESS A/ENTER)", 160, 290, 2, {120, 255, 160, 255});
        } else if (world.phase == chamberborn::RunPhase::GameOver) {
            draw_text(renderer, "SLAIN IN THE ARMORY (PRESS A/ENTER TO RETRY)", 170, 290, 2, {255, 100, 100, 255});
        }

        SDL_RenderPresent(renderer);
    }

    if (pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
