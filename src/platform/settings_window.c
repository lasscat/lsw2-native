#include "settings_window.h"

#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <stdio.h>
#include <string.h>

enum { PANEL_WIDTH = 560, PANEL_HEIGHT = 700 };
enum { TAB_GENERAL, TAB_KEYBINDS };

enum {
    TAB_GENERAL_BUTTON,
    TAB_KEYBINDS_BUTTON,
    PACE_ROW,
    WIDE_ROW,
    RESOLUTION_ROW,
    FILTER_ROW,
    RENDERER_ROW,
    STICK_ROW,
    INTRO_ROW,
    CRASH_ROW,
    FOLDER_ROW,
    CLEAR_BUTTON,
    CRASH_LOGS_BUTTON,
    KEY_ROW_FIRST,
    KEY_ROW_LAST = KEY_ROW_FIRST + DESKTOP_BUTTON_COUNT - 1,
    KEY_CLEAR_BUTTON,
    KEY_RESET_BUTTON,
    DEBUG_TOOLS_BUTTON,
    CANCEL_BUTTON,
    APPLY_BUTTON,
    CONTROL_COUNT
};

typedef struct KeyRowDef {
    const char *label;
    int config_index; /* index into DesktopConfig.keys[] */
} KeyRowDef;

/* Left column (0..5): D-Pad & System. Right column (6..11): Face & Shoulders. */
static const KeyRowDef key_rows[DESKTOP_BUTTON_COUNT] = {
    {"D-Pad Up",    6},
    {"D-Pad Down",  7},
    {"D-Pad Left",  5},
    {"D-Pad Right", 4},
    {"Start",       3},
    {"Select",      2},
    {"A",           0},
    {"B",           1},
    {"X",          10},
    {"Y",          11},
    {"L",           9},
    {"R",           8}
};

static const char *const labels[] = {
    "Presentation", "Top screen", "3D resolution", "Scaling filter", "3D renderer", "Analog stick",
    "Startup intro", "Debug crashes"
};

static SDL_Window *panel;
static SDL_Renderer *panel_renderer;
static DesktopConfig draft;
static int active_tab = TAB_GENERAL;
static int focus = APPLY_BUTTON;
static int selected_key_row = 0;
static int capturing_row = -1;
static bool recording_full;
static const char *error;
static char notice[160];

typedef struct { CGFloat r, g, b; } Color;
static const Color background = {0.082, 0.095, 0.12};
static const Color card = {0.116, 0.134, 0.163};
static const Color divider = {0.175, 0.195, 0.230};
static const Color primary = {0.934, 0.945, 0.968};
static const Color secondary = {0.633, 0.679, 0.746};
static const Color control = {0.181, 0.207, 0.255};
static const Color accent = {0.16, 0.30, 0.56};
static const Color listening_bg = {0.20, 0.36, 0.66};
static const Color highlight = {0.30, 0.54, 0.92};
static const Color warning = {1.0, 0.69, 0.56};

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

static void text(CGContextRef ctx, const char *value, CGFloat x, CGFloat y,
                 CGFloat width, CGFloat size, bool bold, Color rgb) {
    if (!value || !*value) return;
    CFStringRef str = CFStringCreateWithCString(NULL, value, kCFStringEncodingUTF8);
    CTFontRef font = CTFontCreateUIFontForLanguage(
        bold ? kCTFontUIFontEmphasizedSystem : kCTFontUIFontSystem, size, NULL);
    if (str && font) {
        const void *keys[] = {kCTFontAttributeName, kCTForegroundColorFromContextAttributeName};
        const void *values[] = {font, kCFBooleanTrue};
        CFDictionaryRef attrs = CFDictionaryCreate(NULL, keys, values, 2,
                                                    &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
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

static bool control_visible(int index) {
    if (index == TAB_GENERAL_BUTTON || index == TAB_KEYBINDS_BUTTON ||
        index == DEBUG_TOOLS_BUTTON || index == CANCEL_BUTTON || index == APPLY_BUTTON) {
        return true;
    }
    if (active_tab == TAB_GENERAL) {
        return index >= PACE_ROW && index <= CRASH_LOGS_BUTTON;
    }
    return index >= KEY_ROW_FIRST && index <= KEY_RESET_BUTTON;
}

static SDL_FRect control_rect(int index) {
    if (index == TAB_GENERAL_BUTTON) return (SDL_FRect){347, 27, 92, 26};
    if (index == TAB_KEYBINDS_BUTTON) return (SDL_FRect){441, 27, 92, 26};
    if (index >= PACE_ROW && index <= CRASH_ROW) {
        return (SDL_FRect){330, 101.0f + (index - PACE_ROW) * 44, 188, 32};
    }
    if (index >= KEY_ROW_FIRST && index <= KEY_ROW_LAST) {
        int slot = index - KEY_ROW_FIRST;
        int col = slot / 6;
        int row = slot % 6;
        float x = col == 0 ? 142.0f : 388.0f;
        float w = col == 0 ? 128.0f : 130.0f;
        return (SDL_FRect){x, 144.0f + row * 50.0f, w, 34.0f};
    }
    switch (index) {
    case FOLDER_ROW: return (SDL_FRect){330, 478, 117, 34};
    case CLEAR_BUTTON: return (SDL_FRect){454, 478, 64, 34};
    case CRASH_LOGS_BUTTON: return (SDL_FRect){392, 552, 126, 34};
    case KEY_CLEAR_BUTTON: return (SDL_FRect){42, 540, 136, 34};
    case KEY_RESET_BUTTON: return (SDL_FRect){190, 540, 144, 34};
    case DEBUG_TOOLS_BUTTON: return (SDL_FRect){24, 642, 146, 36};
    case CANCEL_BUTTON: return (SDL_FRect){338, 642, 90, 36};
    default: return (SDL_FRect){440, 642, 96, 36};
    }
}

static const char *value_for_row(int index) {
    static const char *const resolutions[] = {"1×", "2×", "3×", "4×"};
    static const char *const filters[] = {"Nearest", "Integer", "Linear"};
    switch (index) {
    case PACE_ROW: return draft.present_60 ? "60 Hz presentation" : "DS timing";
    case WIDE_ROW: return draft.widescreen ? "Widescreen" : "Original 4:3";
    case RESOLUTION_ROW: return resolutions[draft.resolution_scale - 1];
    case FILTER_ROW: return filters[draft.scale];
    case RENDERER_ROW: return draft.gpu_3d ? "Metal" : "Software";
    case STICK_ROW: return draft.analog_stick ? "360° analog" : "Eight-way";
    case INTRO_ROW: return draft.skip_intro ? "Skip on launch" : "Play on launch";
    default: return draft.debug_crashes ? "On" : "Off";
    }
}

static const char *key_label_for_scancode(SDL_Scancode code) {
    if (code == SDL_SCANCODE_UNKNOWN) return "None";
    const char *name = SDL_GetScancodeName(code);
    return (name && *name) ? name : "None";
}

static void button_styled(CGContextRef ctx, int index, const char *name, bool cycle, bool enabled,
                          bool active_style, bool bold_text) {
    SDL_FRect box = control_rect(index);
    if (focus == index) {
        fill(ctx, (SDL_FRect){box.x - 2, box.y - 2, box.w + 4, box.h + 4}, highlight, 9);
    }
    Color bg = active_style ? accent : (enabled ? control : card);
    if (index >= KEY_ROW_FIRST && index <= KEY_ROW_LAST && capturing_row == index - KEY_ROW_FIRST) {
        bg = listening_bg;
    }
    fill(ctx, box, bg, 7);
    text(ctx, name, box.x + 12, box.y + (box.h - 18) * 0.5f, box.w - (cycle ? 34 : 18), 14,
         bold_text, enabled ? primary : secondary);
    if (cycle) text(ctx, "↔", box.x + box.w - 28, box.y + 6, 19, 15, false, secondary);
}

static void button(CGContextRef ctx, int index, const char *name, bool cycle, bool enabled) {
    button_styled(ctx, index, name, cycle, enabled, index == APPLY_BUTTON, index == APPLY_BUTTON);
}

static void draw_tabs(CGContextRef ctx) {
    fill(ctx, (SDL_FRect){344, 24, 192, 32}, card, 9);
    for (int t = 0; t < 2; t++) {
        int idx = t == 0 ? TAB_GENERAL_BUTTON : TAB_KEYBINDS_BUTTON;
        SDL_FRect box = control_rect(idx);
        bool selected = active_tab == t;
        if (focus == idx) {
            fill(ctx, (SDL_FRect){box.x - 2, box.y - 2, box.w + 4, box.h + 4}, highlight, 8);
        }
        if (selected) fill(ctx, box, accent, 6);
        text(ctx, t == 0 ? "General" : "Keybinds", box.x + (t == 0 ? 18 : 14), box.y + 4,
             box.w - 16, 14, selected, selected ? primary : secondary);
    }
}

static void draw_general_tab(CGContextRef ctx) {
    text(ctx, "Display, input, and diagnostics", 25, 70, 460, 15, true, secondary);
    fill(ctx, (SDL_FRect){24, 94, 512, 360}, card, 12);
    for (int i = PACE_ROW; i <= CRASH_ROW; i++) {
        SDL_FRect box = control_rect(i);
        text(ctx, labels[i - PACE_ROW], 42, box.y + 7, 255, 16, false, primary);
        button(ctx, i, value_for_row(i), true, true);
        if (i < CRASH_ROW) fill(ctx, (SDL_FRect){42, box.y + 38, 476, 1}, divider, 0);
    }

    fill(ctx, (SDL_FRect){24, 464, 512, 64}, card, 12);
    text(ctx, "Texture pack", 42, 473, 245, 16, false, primary);
    const char *name = draft.texture_pack ? strrchr(draft.texture_pack, '/') : NULL;
    name = name && name[1] ? name + 1 : draft.texture_pack;
    text(ctx, name ? name : "None selected", 42, 496, 272, 13, false, secondary);
    button(ctx, FOLDER_ROW, "Choose Folder", false, true);
    button(ctx, CLEAR_BUTTON, "Clear", false, draft.texture_pack != NULL);

    fill(ctx, (SDL_FRect){24, 538, 512, 64}, card, 12);
    text(ctx, "Crash logs", 42, 547, 245, 16, false, primary);
    const char *crash_status = !draft.debug_crashes
        ? "Off - enable to record replayable crash logs"
        : recording_full
            ? "Recording full replay from launch"
            : "Crash capture active (relaunch for full replay)";
    text(ctx, crash_status, 42, 570, 340, 13, false, secondary);
    button(ctx, CRASH_LOGS_BUTTON, "Open Folder", false, true);
}

static void draw_keybinds_tab(CGContextRef ctx) {
    text(ctx, "Keyboard controls for DS buttons", 25, 70, 460, 15, true, secondary);
    fill(ctx, (SDL_FRect){24, 94, 512, 368}, card, 12);
    text(ctx, "D-Pad & System", 42, 108, 220, 13, true, secondary);
    text(ctx, "Buttons", 294, 108, 220, 13, true, secondary);
    fill(ctx, (SDL_FRect){42, 132, 476, 1}, divider, 0);
    fill(ctx, (SDL_FRect){280, 106, 1, 344}, divider, 0);

    for (int slot = 0; slot < DESKTOP_BUTTON_COUNT; slot++) {
        int ctrl = KEY_ROW_FIRST + slot;
        SDL_FRect box = control_rect(ctrl);
        int col = slot / 6;
        int row = slot % 6;
        float lx = col == 0 ? 42.0f : 294.0f;
        float lw = col == 0 ? 96.0f : 88.0f;
        bool is_capturing = capturing_row == slot;
        bool is_selected = selected_key_row == slot;
        SDL_Scancode code = draft.keys[key_rows[slot].config_index];
        text(ctx, key_rows[slot].label, lx, box.y + 8, lw, 15, is_capturing || is_selected, primary);
        const char *val = is_capturing ? "Press key..." : key_label_for_scancode(code);
        bool bound = is_capturing || code != SDL_SCANCODE_UNKNOWN;
        button_styled(ctx, ctrl, val, false, bound, is_capturing, is_capturing);
        if (row < 5) {
            fill(ctx, (SDL_FRect){lx, box.y + 42, col == 0 ? 228.0f : 224.0f, 1}, divider, 0);
        }
    }

    fill(ctx, (SDL_FRect){24, 474, 512, 114}, card, 12);
    if (capturing_row >= 0) {
        char prompt[128];
        snprintf(prompt, sizeof prompt,
                 "Listening for %s — press any key to bind, or Esc to cancel.",
                 key_rows[capturing_row].label);
        text(ctx, prompt, 42, 488, 476, 14, true, warning);
    } else {
        text(ctx, "Click a key (or press Return) to rebind. Right-click a key to clear.",
             42, 488, 476, 13, false, primary);
    }
    text(ctx, "F1–F12 and Esc are reserved for app shortcuts. Changes save on Apply.",
         42, 510, 476, 13, false, secondary);

    int target_row = capturing_row >= 0 ? capturing_row : selected_key_row;
    bool can_clear = target_row >= 0 && target_row < DESKTOP_BUTTON_COUNT &&
                     draft.keys[key_rows[target_row].config_index] != SDL_SCANCODE_UNKNOWN;
    button(ctx, KEY_CLEAR_BUTTON, "Clear Selected", false, can_clear);
    button(ctx, KEY_RESET_BUTTON, "Reset Defaults", false, true);
}

static void draw_controls(CGContextRef ctx) {
    fill(ctx, (SDL_FRect){0, 0, PANEL_WIDTH, PANEL_HEIGHT}, background, 0);
    text(ctx, "Settings", 24, 22, 300, 29, true, primary);
    draw_tabs(ctx);

    if (active_tab == TAB_GENERAL) draw_general_tab(ctx);
    else draw_keybinds_tab(ctx);

    if (error) text(ctx, error, 25, 614, 512, 13, false, warning);
    else if (notice[0]) text(ctx, notice, 25, 614, 512, 13, false, secondary);
    button(ctx, DEBUG_TOOLS_BUTTON, "Debug Tools (F12)", false, true);
    button(ctx, CANCEL_BUTTON, "Cancel", false, true);
    button(ctx, APPLY_BUTTON, "Apply", false, true);
}

static bool draw(void) {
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
        return SDL_SetError("Could not create the settings canvas");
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

static int step_visible_focus(int current, int dir) {
    for (int n = 0; n < CONTROL_COUNT; n++) {
        current = (current + CONTROL_COUNT + dir) % CONTROL_COUNT;
        if (control_visible(current)) return current;
    }
    return APPLY_BUTTON;
}

static void switch_tab(int tab) {
    if (active_tab == tab) return;
    active_tab = tab;
    capturing_row = -1;
    error = NULL;
    notice[0] = '\0';
    if (!control_visible(focus)) {
        focus = tab == TAB_GENERAL ? PACE_ROW : KEY_ROW_FIRST;
    }
    draw();
}

static void clear_key_row(int row) {
    if (row < 0 || row >= DESKTOP_BUTTON_COUNT) return;
    int cfg_idx = key_rows[row].config_index;
    draft.keys[cfg_idx] = SDL_SCANCODE_UNKNOWN;
    capturing_row = -1;
    selected_key_row = row;
    error = NULL;
    snprintf(notice, sizeof notice, "Cleared %s binding.", key_rows[row].label);
    draw();
}

static void assign_captured_key(SDL_Scancode code) {
    if (capturing_row < 0 || capturing_row >= DESKTOP_BUTTON_COUNT) return;
    if (code == SDL_SCANCODE_ESCAPE) {
        capturing_row = -1;
        error = NULL;
        draw();
        return;
    }
    if (code == SDL_SCANCODE_UNKNOWN) return;
    if (desktop_key_reserved(code)) {
        error = "F1–F12 and Escape are reserved for app shortcuts.";
        draw();
        return;
    }
    int row = capturing_row;
    int cfg_idx = key_rows[row].config_index;
    const char *moved_from = NULL;
    for (int i = 0; i < DESKTOP_BUTTON_COUNT; i++) {
        int other_cfg = key_rows[i].config_index;
        if (other_cfg != cfg_idx && draft.keys[other_cfg] == code) {
            draft.keys[other_cfg] = SDL_SCANCODE_UNKNOWN;
            moved_from = key_rows[i].label;
        }
    }
    draft.keys[cfg_idx] = code;
    selected_key_row = row;
    capturing_row = -1;
    error = NULL;
    const char *kname = key_label_for_scancode(code);
    if (moved_from) {
        snprintf(notice, sizeof notice, "%s moved from %s to %s.",
                 kname, moved_from, key_rows[row].label);
    } else {
        snprintf(notice, sizeof notice, "Bound %s to %s.", key_rows[row].label, kname);
    }
    draw();
}

bool settings_window_open(SDL_Window *parent, const DesktopConfig *current, bool crash_recording_full) {
    if (panel) return SDL_RaiseWindow(panel);
    char *pack = current->texture_pack ? SDL_strdup(current->texture_pack) : NULL;
    if (current->texture_pack && !pack) return SDL_SetError("Could not copy the texture pack path");
    draft = *current;
    draft.texture_pack = pack;
    active_tab = TAB_GENERAL;
    focus = APPLY_BUTTON;
    selected_key_row = 0;
    capturing_row = -1;
    recording_full = crash_recording_full;
    error = NULL;
    notice[0] = '\0';
    if (SDL_CreateWindowAndRenderer("LSW2 Native Settings", PANEL_WIDTH, PANEL_HEIGHT,
                                    SDL_WINDOW_HIGH_PIXEL_DENSITY, &panel, &panel_renderer)) {
        if (SDL_SetWindowParent(panel, parent)) SDL_SetWindowModal(panel, true);
        if (draw()) {
            SDL_RaiseWindow(panel);
            return true;
        }
    }
    char detail[256];
    SDL_strlcpy(detail, SDL_GetError(), sizeof detail);
    settings_window_close();
    return SDL_SetError("%s", detail);
}

SDL_Window *settings_window_get(void) {
    return panel;
}

const DesktopConfig *settings_window_draft(void) {
    return &draft;
}

static DesktopSettingsAction activate(int index, int step) {
    error = NULL;
    notice[0] = '\0';
    if (index == TAB_GENERAL_BUTTON) {
        switch_tab(TAB_GENERAL);
        return SETTINGS_NONE;
    }
    if (index == TAB_KEYBINDS_BUTTON) {
        switch_tab(TAB_KEYBINDS);
        return SETTINGS_NONE;
    }
    if (index >= KEY_ROW_FIRST && index <= KEY_ROW_LAST) {
        int row = index - KEY_ROW_FIRST;
        selected_key_row = row;
        capturing_row = (capturing_row == row) ? -1 : row;
        draw();
        return SETTINGS_NONE;
    }
    switch (index) {
    case PACE_ROW: draft.present_60 = !draft.present_60; break;
    case WIDE_ROW: draft.widescreen = !draft.widescreen; break;
    case RESOLUTION_ROW:
        draft.resolution_scale = (draft.resolution_scale - 1 + DS_MAX_RENDER_SCALE + step) %
                                 DS_MAX_RENDER_SCALE + 1;
        break;
    case FILTER_ROW: draft.scale = (ScreenScale)((draft.scale + SCALE_COUNT + step) % SCALE_COUNT); break;
    case RENDERER_ROW: draft.gpu_3d = !draft.gpu_3d; break;
    case STICK_ROW: draft.analog_stick = !draft.analog_stick; break;
    case INTRO_ROW: draft.skip_intro = !draft.skip_intro; break;
    case CRASH_ROW: draft.debug_crashes = !draft.debug_crashes; break;
    case FOLDER_ROW: return SETTINGS_CHOOSE_FOLDER;
    case CLEAR_BUTTON: settings_window_folder(NULL); return SETTINGS_NONE;
    case CRASH_LOGS_BUTTON: return SETTINGS_OPEN_CRASH_LOGS;
    case KEY_CLEAR_BUTTON:
        clear_key_row(capturing_row >= 0 ? capturing_row : selected_key_row);
        return SETTINGS_NONE;
    case KEY_RESET_BUTTON: {
        DesktopConfig defaults;
        desktop_config_defaults(&defaults);
        memcpy(draft.keys, defaults.keys, sizeof draft.keys);
        capturing_row = -1;
        snprintf(notice, sizeof notice, "Keyboard bindings reset to defaults.");
        break;
    }
    case DEBUG_TOOLS_BUTTON: return SETTINGS_OPEN_DEBUG_TOOLS;
    case CANCEL_BUTTON: return SETTINGS_CANCEL;
    case APPLY_BUTTON: return SETTINGS_APPLY;
    default: break;
    }
    draw();
    return SETTINGS_NONE;
}

DesktopSettingsAction settings_window_event(const SDL_Event *event, bool dialog_pending) {
    if (event->type == SDL_EVENT_WINDOW_EXPOSED || event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) draw();
    if (dialog_pending) return SETTINGS_NONE;
    if (event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) return SETTINGS_CANCEL;
    if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
        if (capturing_row >= 0) {
            assign_captured_key(event->key.scancode);
            return SETTINGS_NONE;
        }
        switch (event->key.scancode) {
        case SDL_SCANCODE_ESCAPE: return SETTINGS_CANCEL;
        case SDL_SCANCODE_TAB:
            focus = step_visible_focus(focus, (event->key.mod & SDL_KMOD_SHIFT) ? -1 : 1);
            if (focus >= KEY_ROW_FIRST && focus <= KEY_ROW_LAST) {
                selected_key_row = focus - KEY_ROW_FIRST;
            }
            draw();
            break;
        case SDL_SCANCODE_UP:
        case SDL_SCANCODE_DOWN:
            focus = step_visible_focus(focus, event->key.scancode == SDL_SCANCODE_UP ? -1 : 1);
            if (focus >= KEY_ROW_FIRST && focus <= KEY_ROW_LAST) {
                selected_key_row = focus - KEY_ROW_FIRST;
            }
            draw();
            break;
        case SDL_SCANCODE_LEFT:
        case SDL_SCANCODE_RIGHT: {
            int dir = event->key.scancode == SDL_SCANCODE_LEFT ? -1 : 1;
            if (focus == TAB_GENERAL_BUTTON || focus == TAB_KEYBINDS_BUTTON) {
                int next_tab = active_tab == TAB_GENERAL ? TAB_KEYBINDS : TAB_GENERAL;
                focus = next_tab == TAB_GENERAL ? TAB_GENERAL_BUTTON : TAB_KEYBINDS_BUTTON;
                switch_tab(next_tab);
            } else if (active_tab == TAB_GENERAL && focus >= PACE_ROW && focus <= CRASH_ROW) {
                return activate(focus, dir);
            } else if (active_tab == TAB_KEYBINDS && focus >= KEY_ROW_FIRST && focus <= KEY_ROW_LAST) {
                int slot = focus - KEY_ROW_FIRST;
                slot = (slot + 6) % DESKTOP_BUTTON_COUNT;
                focus = KEY_ROW_FIRST + slot;
                selected_key_row = slot;
                draw();
            }
            break;
        }
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:
        case SDL_SCANCODE_SPACE:
            return activate(focus, 1);
        default:
            break;
        }
    }
    if (event->type == SDL_EVENT_MOUSE_BUTTON_UP &&
        (event->button.button == SDL_BUTTON_LEFT || event->button.button == SDL_BUTTON_RIGHT)) {
        int width, height;
        if (!SDL_GetWindowSize(panel, &width, &height) || width <= 0 || height <= 0) return SETTINGS_NONE;
        SDL_FPoint point = {event->button.x * PANEL_WIDTH / width, event->button.y * PANEL_HEIGHT / height};
        for (int i = 0; i < CONTROL_COUNT; i++) {
            if (!control_visible(i)) continue;
            SDL_FRect box = control_rect(i);
            if (SDL_PointInRectFloat(&point, &box)) {
                focus = i;
                if (event->button.button == SDL_BUTTON_RIGHT) {
                    if (i >= KEY_ROW_FIRST && i <= KEY_ROW_LAST) {
                        clear_key_row(i - KEY_ROW_FIRST);
                    }
                    return SETTINGS_NONE;
                }
                if (capturing_row >= 0 && (i < KEY_ROW_FIRST || i > KEY_ROW_LAST) &&
                    i != KEY_CLEAR_BUTTON) {
                    capturing_row = -1;
                }
                return activate(i, 1);
            }
        }
        if (capturing_row >= 0) {
            capturing_row = -1;
            draw();
        }
    }
    return SETTINGS_NONE;
}

void settings_window_folder(const char *path) {
    char *copy = path ? SDL_strdup(path) : NULL;
    if (path && !copy) {
        settings_window_error("Could not store the selected folder.");
        return;
    }
    SDL_free(draft.texture_pack);
    draft.texture_pack = copy;
    error = NULL;
    draw();
}

void settings_window_error(const char *message) {
    error = message;
    notice[0] = '\0';
    draw();
}

void settings_window_close(void) {
    if (panel_renderer) SDL_DestroyRenderer(panel_renderer);
    if (panel) SDL_DestroyWindow(panel);
    panel_renderer = NULL;
    panel = NULL;
    capturing_row = -1;
    SDL_free(draft.texture_pack);
    draft.texture_pack = NULL;
}
