#include "debug_window.h"

#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <stdio.h>
#include <string.h>

enum { PANEL_WIDTH = 560, PANEL_HEIGHT = 790 };
enum {
    BTN_GAME_SPEED,
    BTN_AUTO_FF,
    BTN_FREEZE_GAME,
    BTN_FREECAM,
    BTN_MOVE_SPEED,
    BTN_GOD_MODE,
    BTN_MOON_JUMP,
    BTN_NOCLIP,
    BTN_CHAR_M10,
    BTN_CHAR_M1,
    BTN_CHAR_P1,
    BTN_CHAR_P10,
    BTN_CHAR_SWAP,
    BTN_SLOT_M10,
    BTN_SLOT_M1,
    BTN_SLOT_P1,
    BTN_SLOT_P10,
    BTN_WARP_GO,
    BTN_WARP_RELOAD,
    BTN_WARP_CANTINA,
    BTN_WARP_PREV,
    BTN_WARP_NEXT,
    BTN_RESET_ALL,
    BTN_UNLOCK_100,
    BTN_CLOSE,
    CONTROL_COUNT
};

static const char *const toggle_labels[] = {
    "Game speed",
    "Auto-FF cutscenes / loads",
    "Freeze game (pause world)",
    "Freecam (DS Source / Regular)",
    "Player move speed",
    "God mode (invincible)",
    "Moon jump (hold B to fly)",
    "Noclip (B up, Select down)"
};

static SDL_Window *panel;
static SDL_Renderer *panel_renderer;
static DebugPanelState cached;
static u32 selected_slot = 6u; /* Blockade Runner 1 */
static u32 selected_char = 0u;
static int focus = BTN_CHAR_SWAP;
static char status_notice[160];

typedef struct { CGFloat r, g, b; } Color;
static const Color background = {0.082, 0.095, 0.12};
static const Color card       = {0.116, 0.134, 0.163};
static const Color divider    = {0.175, 0.195, 0.230};
static const Color primary    = {0.934, 0.945, 0.968};
static const Color secondary  = {0.633, 0.679, 0.746};
static const Color control    = {0.181, 0.207, 0.255};
static const Color active_bg  = {0.16, 0.36, 0.28};
static const Color accent_bg  = {0.16, 0.30, 0.56};
static const Color highlight  = {0.30, 0.54, 0.92};
static const Color warning    = {1.0, 0.76, 0.48};

static CGRect cocoa_rect(SDL_FRect box) {
    return CGRectMake(box.x, PANEL_HEIGHT - box.y - box.h, box.w, box.h);
}

static void color(CGContextRef ctx, Color rgb) {
    CGContextSetRGBFillColor(ctx, rgb.r, rgb.g, rgb.b, 1);
}

static void fill(CGContextRef ctx, SDL_FRect box, Color rgb, int radius) {
    color(ctx, rgb);
    CGRect bounds = cocoa_rect(box);
    if (!radius) {
        CGContextFillRect(ctx, bounds);
        return;
    }
    CGPathRef path = CGPathCreateWithRoundedRect(bounds, radius, radius, NULL);
    if (path) {
        CGContextAddPath(ctx, path);
        CGContextFillPath(ctx);
        CGPathRelease(path);
    }
}

static void draw_text(CGContextRef ctx, const char *value, CGFloat x, CGFloat y,
                      CGFloat width, CGFloat size, bool bold, Color rgb) {
    if (!value || !*value) return;
    CFStringRef str = CFStringCreateWithCString(NULL, value, kCFStringEncodingUTF8);
    CTFontRef font = CTFontCreateUIFontForLanguage(
        bold ? kCTFontUIFontEmphasizedSystem : kCTFontUIFontSystem, size, NULL);
    if (str && font) {
        const void *keys[] = {kCTFontAttributeName, kCTForegroundColorFromContextAttributeName};
        const void *values[] = {font, kCFBooleanTrue};
        CFDictionaryRef attrs = CFDictionaryCreate(NULL, keys, values, 2,
                                                   &kCFTypeDictionaryKeyCallBacks,
                                                   &kCFTypeDictionaryValueCallBacks);
        CFAttributedStringRef attributed = attrs ? CFAttributedStringCreate(NULL, str, attrs) : NULL;
        CTLineRef line = attributed ? CTLineCreateWithAttributedString(attributed) : NULL;
        if (line) {
            CGContextSaveGState(ctx);
            CGContextClipToRect(ctx, CGRectMake(x, PANEL_HEIGHT - y - size * 1.5, width, size * 1.75));
            color(ctx, rgb);
            CGContextSetTextPosition(ctx, x, PANEL_HEIGHT - y - CTFontGetAscent(font));
            CTLineDraw(line, ctx);
            CGContextRestoreGState(ctx);
            CFRelease(line);
        }
        if (attributed) CFRelease(attributed);
        if (attrs) CFRelease(attrs);
    }
    if (str) CFRelease(str);
    if (font) CFRelease(font);
}

static SDL_FRect control_rect(int index) {
    if (index <= BTN_NOCLIP) {
        return (SDL_FRect){364, 174.0f + index * 34.0f, 156, 26};
    }
    switch (index) {
    case BTN_CHAR_M10:     return (SDL_FRect){40, 514, 62, 30};
    case BTN_CHAR_M1:      return (SDL_FRect){110, 514, 56, 30};
    case BTN_CHAR_P1:      return (SDL_FRect){174, 514, 56, 30};
    case BTN_CHAR_P10:     return (SDL_FRect){238, 514, 62, 30};
    case BTN_CHAR_SWAP:    return (SDL_FRect){312, 514, 208, 30};

    case BTN_SLOT_M10:     return (SDL_FRect){40, 622, 62, 30};
    case BTN_SLOT_M1:      return (SDL_FRect){110, 622, 56, 30};
    case BTN_SLOT_P1:      return (SDL_FRect){174, 622, 56, 30};
    case BTN_SLOT_P10:     return (SDL_FRect){238, 622, 62, 30};
    case BTN_WARP_GO:      return (SDL_FRect){312, 622, 208, 30};

    case BTN_WARP_RELOAD:  return (SDL_FRect){40, 660, 114, 30};
    case BTN_WARP_CANTINA: return (SDL_FRect){162, 660, 114, 30};
    case BTN_WARP_PREV:    return (SDL_FRect){284, 660, 114, 30};
    case BTN_WARP_NEXT:    return (SDL_FRect){406, 660, 114, 30};

    case BTN_RESET_ALL:    return (SDL_FRect){24, 740, 120, 34};
    case BTN_UNLOCK_100:   return (SDL_FRect){158, 740, 168, 34};
    default:               return (SDL_FRect){446, 740, 90, 34};
    }
}

static void draw_button(CGContextRef ctx, int index, const char *name,
                        bool cycle, bool is_accent, bool is_on, bool enabled) {
    SDL_FRect box = control_rect(index);
    if (focus == index) {
        fill(ctx, (SDL_FRect){box.x - 2, box.y - 2, box.w + 4, box.h + 4}, highlight, 8);
    }
    Color bg = !enabled ? card : is_accent ? accent_bg : is_on ? active_bg : control;
    fill(ctx, box, bg, 6);
    draw_text(ctx, name, box.x + 11, box.y + (box.h > 28 ? 6 : 5), box.w - (cycle ? 28 : 16), 13.0,
              is_accent || is_on, enabled ? primary : secondary);
    if (cycle) draw_text(ctx, "↔", box.x + box.w - 22, box.y + (box.h > 28 ? 5 : 4), 18, 13.5, false, secondary);
}

static const char *game_speed_label(int speed, bool turbo) {
    if (turbo) return "Turbo (Tab)";
    switch (speed) {
    case 0: return "Max";
    case 2: return "2×";
    case 4: return "4×";
    default: return "1×";
    }
}

static const char *freecam_label(DsDebugFreecamMode mode) {
    switch (mode) {
    case DS_FREECAM_SOURCE:  return "Source (DS)";
    case DS_FREECAM_REGULAR: return "Regular";
    default:                 return "Off";
    }
}

static void draw_controls(CGContextRef ctx) {
    fill(ctx, (SDL_FRect){0, 0, PANEL_WIDTH, PANEL_HEIGHT}, background, 0);
    draw_text(ctx, "Debug Tools", 24, 16, 300, 25, true, primary);
    draw_text(ctx, "Freeze, freecam, character swap, level warp & 100% unlock",
              24, 47, 512, 13.0, false, secondary);

    /* Card 1: Live Game Status */
    fill(ctx, (SDL_FRect){24, 72, 512, 86}, card, 10);
    char line1[180], line2[180];
    if (cached.status.in_level && cached.status.level_slot < DS_DEBUG_SLOT_COUNT) {
        snprintf(line1, sizeof(line1), "Slot #%02u · %s (%s)%s%s",
                 cached.status.level_slot,
                 ds_debug_slot_name(cached.status.level_slot),
                 ds_debug_slot_kind(cached.status.level_slot),
                 cached.status.in_cutscene ? " [Cut]" : "",
                 cached.freeze_game ? " [Frozen]" : "");
    } else {
        snprintf(line1, sizeof(line1), "Not in level (base 0x%x · overlay 0x%x · Save %u%%)",
                 cached.status.base_state, cached.status.overlay_state,
                 (unsigned)cached.status.save_percent);
    }
    if (cached.status.player_va != 0u) {
        char cname[64];
        ds_debug_char_name(cached.status.char_id, cname, sizeof(cname));
        snprintf(line2, sizeof(line2), "Char #%02u %s · Pos (%.1f, %.1f, %.1f) · HP %d/%d",
                 (unsigned)cached.status.char_id, cname,
                 cached.status.pos_x / 4096.0,
                 cached.status.pos_y / 4096.0,
                 cached.status.pos_z / 4096.0,
                 (int)cached.status.hp, (int)cached.status.max_hp);
    } else {
        snprintf(line2, sizeof(line2), "Player: none  ·  Overlay: 0x%x  ·  Frame: %u",
                 cached.status.overlay_state, cached.frame);
    }
    draw_text(ctx, line1, 40, 82, 480, 14.0, true, primary);
    draw_text(ctx, line2, 40, 106, 480, 12.2, false, secondary);
    if (cached.pending_warp >= 0) {
        char wbuf[128];
        snprintf(wbuf, sizeof(wbuf), "Warping to #%02d %s...",
                 cached.pending_warp, ds_debug_slot_name((u32)cached.pending_warp));
        draw_text(ctx, wbuf, 40, 130, 480, 12.2, false, warning);
    } else if (status_notice[0]) {
        draw_text(ctx, status_notice, 40, 130, 480, 12.2, false, warning);
    } else if (cached.freecam_mode == DS_FREECAM_SOURCE) {
        draw_text(ctx, "DS Source Freecam: L/R=Fwd/Back  Arrows=Look  Y+Arrows=Strafe/Up/Down",
                  40, 130, 480, 12.0, false, warning);
    } else if (cached.freecam_mode == DS_FREECAM_REGULAR) {
        draw_text(ctx, "Regular Freecam: WASD=Move  Q/E=Down/Up  Arrows/Drag=Look  Shift=Fast",
                  40, 130, 480, 12.0, false, warning);
    } else if (!cached.status.in_level) {
        draw_text(ctx, "Load a save into Cantina or a level to warp, freeze, or swap characters.",
                  40, 130, 480, 12.2, false, secondary);
    } else {
        char sbuf[128];
        snprintf(sbuf, sizeof(sbuf), "Save: %u%%  ·  Cam mode: %u  ·  Frame: %u",
                 (unsigned)cached.status.save_percent, (unsigned)cached.status.cam_mode, cached.frame);
        draw_text(ctx, sbuf, 40, 130, 480, 12.2, false, secondary);
    }

    /* Card 2: Speed, Freeze, Freecam & Gameplay Modifiers */
    fill(ctx, (SDL_FRect){24, 166, 512, 282}, card, 10);
    for (int i = BTN_GAME_SPEED; i <= BTN_NOCLIP; i++) {
        SDL_FRect box = control_rect(i);
        draw_text(ctx, toggle_labels[i], 40, box.y + 4, 314, 14.0, false, primary);
        char val[32];
        bool is_on = false;
        switch (i) {
        case BTN_GAME_SPEED:
            snprintf(val, sizeof(val), "%s", game_speed_label(cached.game_speed, cached.turbo_held));
            is_on = cached.game_speed != 1 || cached.turbo_held;
            break;
        case BTN_AUTO_FF:
            snprintf(val, sizeof(val), "%s", cached.auto_ff_cutscenes ? "On" : "Off");
            is_on = cached.auto_ff_cutscenes;
            break;
        case BTN_FREEZE_GAME:
            snprintf(val, sizeof(val), "%s", cached.freeze_game ? "Frozen" : "Off");
            is_on = cached.freeze_game;
            break;
        case BTN_FREECAM:
            snprintf(val, sizeof(val), "%s", freecam_label(cached.freecam_mode));
            is_on = cached.freecam_mode != DS_FREECAM_OFF;
            break;
        case BTN_MOVE_SPEED:
            snprintf(val, sizeof(val), "%d×", cached.move_speed);
            is_on = cached.move_speed > 1;
            break;
        case BTN_GOD_MODE:
            snprintf(val, sizeof(val), "%s", cached.god_mode ? "On" : "Off");
            is_on = cached.god_mode;
            break;
        case BTN_MOON_JUMP:
            snprintf(val, sizeof(val), "%s", cached.moon_jump ? "On" : "Off");
            is_on = cached.moon_jump;
            break;
        default:
            snprintf(val, sizeof(val), "%s", cached.noclip ? "On" : "Off");
            is_on = cached.noclip;
            break;
        }
        draw_button(ctx, i, val, true, false, is_on, true);
        if (i < BTN_NOCLIP) fill(ctx, (SDL_FRect){40, box.y + 30, 480, 1}, divider, 0);
    }

    /* Card 3: Character Switcher (Anytime) */
    fill(ctx, (SDL_FRect){24, 458, 512, 98}, card, 10);
    draw_text(ctx, "Character swap (0–99, anytime)", 40, 467, 280, 14.0, true, primary);
    char cname[80], ctarget[160];
    ds_debug_char_name(selected_char, cname, sizeof(cname));
    snprintf(ctarget, sizeof(ctarget), "#%02u · %s (%s)",
             selected_char, cname, ds_debug_char_tag(selected_char));
    draw_text(ctx, ctarget, 40, 489, 480, 13.0, false, primary);

    bool can_swap = cached.status.in_level && cached.status.player_va != 0u;
    draw_button(ctx, BTN_CHAR_M10,  "−10",            false, false, false, true);
    draw_button(ctx, BTN_CHAR_M1,   "−1",             false, false, false, true);
    draw_button(ctx, BTN_CHAR_P1,   "+1",             false, false, false, true);
    draw_button(ctx, BTN_CHAR_P10,  "+10",            false, false, false, true);
    draw_button(ctx, BTN_CHAR_SWAP, "Swap Character", false, true,  false, can_swap);

    /* Card 4: Level Warp */
    fill(ctx, (SDL_FRect){24, 566, 512, 136}, card, 10);
    draw_text(ctx, "Level warp (0–73)", 40, 575, 220, 14.0, true, primary);
    char target[160];
    snprintf(target, sizeof(target), "#%02u · %s (%s)",
             selected_slot, ds_debug_slot_name(selected_slot), ds_debug_slot_kind(selected_slot));
    draw_text(ctx, target, 40, 597, 480, 13.0, false, primary);

    bool can_warp = cached.status.in_level;
    draw_button(ctx, BTN_SLOT_M10,     "−10",          false, false, false, true);
    draw_button(ctx, BTN_SLOT_M1,      "−1",           false, false, false, true);
    draw_button(ctx, BTN_SLOT_P1,      "+1",           false, false, false, true);
    draw_button(ctx, BTN_SLOT_P10,     "+10",          false, false, false, true);
    draw_button(ctx, BTN_WARP_GO,      "Warp to Slot", false, true,  false, can_warp);

    draw_button(ctx, BTN_WARP_RELOAD,  "Reload",    false, false, false, can_warp);
    draw_button(ctx, BTN_WARP_CANTINA, "Cantina",   false, false, false, can_warp);
    draw_button(ctx, BTN_WARP_PREV,    "Prev Slot", false, false, false, can_warp);
    draw_button(ctx, BTN_WARP_NEXT,    "Next Slot", false, false, false, can_warp);

    /* Hotkey reference + footer buttons */
    draw_text(ctx, "Keys: P=Freeze  F=Freecam  , .=Char  [ ]=Speed  - ==Move  \\=God  PgUp/Dn=Warp  F12",
              24, 713, 512, 11.5, false, secondary);
    draw_button(ctx, BTN_RESET_ALL,  "Reset All",         false, false, false, true);
    draw_button(ctx, BTN_UNLOCK_100, "Unlock 100% Save",  false, false, false, true);
    draw_button(ctx, BTN_CLOSE,      "Close",             false, false, false, true);
}

static bool draw(void) {
    if (!panel || !panel_renderer) return false;
    int width, height;
    if (!SDL_GetRenderOutputSize(panel_renderer, &width, &height)) return false;
    SDL_Surface *surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_RGBA32);
    if (!surface) return false;
    CGColorSpaceRef space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGContextRef ctx = space ? CGBitmapContextCreate(surface->pixels, width, height, 8, surface->pitch,
                                  space, kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big) : NULL;
    if (space) CGColorSpaceRelease(space);
    if (!ctx) {
        SDL_DestroySurface(surface);
        return SDL_SetError("Could not create the debug panel canvas");
    }
    CGContextScaleCTM(ctx, (CGFloat)width / PANEL_WIDTH, (CGFloat)height / PANEL_HEIGHT);
    draw_controls(ctx);
    CGContextRelease(ctx);
    SDL_Texture *image = SDL_CreateTextureFromSurface(panel_renderer, surface);
    SDL_DestroySurface(surface);
    if (!image) return false;
    bool ok = SDL_RenderTexture(panel_renderer, image, NULL, NULL) && SDL_RenderPresent(panel_renderer);
    SDL_DestroyTexture(image);
    return ok;
}

bool debug_window_open(SDL_Window *parent, const DebugPanelState *state) {
    if (panel) {
        if (state) debug_window_refresh(state, NULL);
        return SDL_RaiseWindow(panel);
    }
    if (state) {
        cached = *state;
        if (state->status.in_level && state->status.level_slot < DS_DEBUG_SLOT_COUNT) {
            selected_slot = state->status.level_slot;
        }
        if (state->status.player_va != 0u && state->status.char_id < DS_DEBUG_CHAR_COUNT) {
            selected_char = state->status.char_id;
        }
    }
    status_notice[0] = '\0';
    focus = BTN_CHAR_SWAP;
    if (SDL_CreateWindowAndRenderer("LSW2 Native Debug Tools", PANEL_WIDTH, PANEL_HEIGHT,
                                    SDL_WINDOW_HIGH_PIXEL_DENSITY, &panel, &panel_renderer)) {
        if (parent) {
            int px = 0, py = 0, pw = 0, ph = 0;
            if (SDL_GetWindowPosition(parent, &px, &py) && SDL_GetWindowSize(parent, &pw, &ph)) {
                SDL_SetWindowPosition(panel, px + pw + 16, py);
            }
        }
        if (draw()) {
            SDL_RaiseWindow(panel);
            return true;
        }
    }
    char detail[256];
    SDL_strlcpy(detail, SDL_GetError(), sizeof(detail));
    debug_window_close();
    return SDL_SetError("%s", detail);
}

SDL_Window *debug_window_get(void) {
    return panel;
}

void debug_window_refresh(const DebugPanelState *state, const char *notice) {
    if (state) cached = *state;
    if (notice) {
        snprintf(status_notice, sizeof(status_notice), "%s", notice);
    }
    if (panel) draw();
}

u32 debug_window_selected_slot(void) {
    return selected_slot;
}

void debug_window_select_slot(u32 slot) {
    selected_slot = slot % DS_DEBUG_SLOT_COUNT;
    if (panel) draw();
}

u32 debug_window_selected_char(void) {
    return selected_char;
}

void debug_window_select_char(u32 char_id) {
    selected_char = char_id % DS_DEBUG_CHAR_COUNT;
    if (panel) draw();
}

static DebugPanelAction activate(int index, int step) {
    status_notice[0] = '\0';
    switch (index) {
    case BTN_GAME_SPEED:
        return step < 0 ? DEBUG_ACTION_GAME_SPEED_PREV : DEBUG_ACTION_GAME_SPEED_NEXT;
    case BTN_AUTO_FF:
        return DEBUG_ACTION_TOGGLE_AUTO_FF;
    case BTN_FREEZE_GAME:
        return DEBUG_ACTION_TOGGLE_FREEZE;
    case BTN_FREECAM:
        return step < 0 ? DEBUG_ACTION_FREECAM_PREV : DEBUG_ACTION_FREECAM_NEXT;
    case BTN_MOVE_SPEED:
        return step < 0 ? DEBUG_ACTION_MOVE_SPEED_PREV : DEBUG_ACTION_MOVE_SPEED_NEXT;
    case BTN_GOD_MODE:
        return DEBUG_ACTION_TOGGLE_GOD_MODE;
    case BTN_MOON_JUMP:
        return DEBUG_ACTION_TOGGLE_MOON_JUMP;
    case BTN_NOCLIP:
        return DEBUG_ACTION_TOGGLE_NOCLIP;
    case BTN_CHAR_M10:
        selected_char = (selected_char + DS_DEBUG_CHAR_COUNT - 10u) % DS_DEBUG_CHAR_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_CHAR_M1:
        selected_char = (selected_char + DS_DEBUG_CHAR_COUNT - 1u) % DS_DEBUG_CHAR_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_CHAR_P1:
        selected_char = (selected_char + 1u) % DS_DEBUG_CHAR_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_CHAR_P10:
        selected_char = (selected_char + 10u) % DS_DEBUG_CHAR_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_CHAR_SWAP:
        return DEBUG_ACTION_CHAR_SWAP_SELECTED;
    case BTN_SLOT_M10:
        selected_slot = (selected_slot + DS_DEBUG_SLOT_COUNT - 10u) % DS_DEBUG_SLOT_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_SLOT_M1:
        selected_slot = (selected_slot + DS_DEBUG_SLOT_COUNT - 1u) % DS_DEBUG_SLOT_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_SLOT_P1:
        selected_slot = (selected_slot + 1u) % DS_DEBUG_SLOT_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_SLOT_P10:
        selected_slot = (selected_slot + 10u) % DS_DEBUG_SLOT_COUNT;
        draw();
        return DEBUG_ACTION_NONE;
    case BTN_WARP_GO:      return DEBUG_ACTION_WARP_SELECTED;
    case BTN_WARP_RELOAD:  return DEBUG_ACTION_WARP_RELOAD;
    case BTN_WARP_CANTINA: return DEBUG_ACTION_WARP_CANTINA;
    case BTN_WARP_PREV:    return DEBUG_ACTION_WARP_PREV;
    case BTN_WARP_NEXT:    return DEBUG_ACTION_WARP_NEXT;
    case BTN_RESET_ALL:    return DEBUG_ACTION_RESET_ALL;
    case BTN_UNLOCK_100:   return DEBUG_ACTION_UNLOCK_100;
    case BTN_CLOSE:        return DEBUG_ACTION_CLOSE;
    default:               return DEBUG_ACTION_NONE;
    }
}

DebugPanelAction debug_window_event(const SDL_Event *event) {
    if (!panel || !event) return DEBUG_ACTION_NONE;
    if (event->type == SDL_EVENT_WINDOW_EXPOSED || event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        draw();
    }
    if (event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) return DEBUG_ACTION_CLOSE;
    if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
        switch (event->key.scancode) {
        case SDL_SCANCODE_ESCAPE:
        case SDL_SCANCODE_F12:
            return DEBUG_ACTION_CLOSE;
        case SDL_SCANCODE_D:
            if (event->key.mod & SDL_KMOD_GUI) return DEBUG_ACTION_CLOSE;
            break;
        case SDL_SCANCODE_TAB:
            focus = (focus + CONTROL_COUNT + ((event->key.mod & SDL_KMOD_SHIFT) ? -1 : 1)) % CONTROL_COUNT;
            draw();
            break;
        case SDL_SCANCODE_UP:
        case SDL_SCANCODE_DOWN:
            focus = (focus + CONTROL_COUNT + (event->key.scancode == SDL_SCANCODE_UP ? -1 : 1)) % CONTROL_COUNT;
            draw();
            break;
        case SDL_SCANCODE_LEFT:
        case SDL_SCANCODE_RIGHT:
            if (focus <= BTN_NOCLIP) {
                return activate(focus, event->key.scancode == SDL_SCANCODE_LEFT ? -1 : 1);
            }
            if (focus >= BTN_CHAR_M10 && focus <= BTN_CHAR_SWAP) {
                selected_char = (selected_char + DS_DEBUG_CHAR_COUNT +
                                 (event->key.scancode == SDL_SCANCODE_LEFT ? -1u : 1u)) % DS_DEBUG_CHAR_COUNT;
                draw();
            } else if (focus >= BTN_SLOT_M10 && focus <= BTN_WARP_GO) {
                selected_slot = (selected_slot + DS_DEBUG_SLOT_COUNT +
                                 (event->key.scancode == SDL_SCANCODE_LEFT ? -1u : 1u)) % DS_DEBUG_SLOT_COUNT;
                draw();
            }
            break;
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:
        case SDL_SCANCODE_SPACE:
            return activate(focus, 1);
        default:
            break;
        }
    }
    if (event->type == SDL_EVENT_MOUSE_BUTTON_UP && event->button.button == SDL_BUTTON_LEFT) {
        int width, height;
        if (!SDL_GetWindowSize(panel, &width, &height) || width <= 0 || height <= 0) {
            return DEBUG_ACTION_NONE;
        }
        SDL_FPoint point = {event->button.x * PANEL_WIDTH / width, event->button.y * PANEL_HEIGHT / height};
        for (int i = 0; i < CONTROL_COUNT; i++) {
            SDL_FRect box = control_rect(i);
            if (SDL_PointInRectFloat(&point, &box)) {
                focus = i;
                return activate(i, 1);
            }
        }
    }
    return DEBUG_ACTION_NONE;
}

void debug_window_close(void) {
    if (panel_renderer) SDL_DestroyRenderer(panel_renderer);
    if (panel) SDL_DestroyWindow(panel);
    panel_renderer = NULL;
    panel = NULL;
}
