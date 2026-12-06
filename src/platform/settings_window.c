#include "settings_window.h"

#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <string.h>

enum { PANEL_WIDTH = 560, PANEL_HEIGHT = 700 };
enum {
    PACE_ROW, WIDE_ROW, RESOLUTION_ROW, FILTER_ROW, RENDERER_ROW, STICK_ROW, INTRO_ROW, CRASH_ROW,
    FOLDER_ROW, CLEAR_BUTTON, CRASH_LOGS_BUTTON, DEBUG_TOOLS_BUTTON, CANCEL_BUTTON, APPLY_BUTTON,
    CONTROL_COUNT
};

static const char *const labels[] = {
    "Presentation", "Top screen", "3D resolution", "Scaling filter", "3D renderer", "Analog stick",
    "Startup intro", "Debug crashes"
};

static SDL_Window *panel;
static SDL_Renderer *panel_renderer;
static DesktopConfig draft;
static int focus = APPLY_BUTTON;
static bool recording_full;
static const char *error;

typedef struct { CGFloat r, g, b; } Color;
static const Color background = {0.082, 0.095, 0.12};
static const Color card = {0.116, 0.134, 0.163};
static const Color divider = {0.175, 0.195, 0.230};
static const Color primary = {0.934, 0.945, 0.968};
static const Color secondary = {0.633, 0.679, 0.746};
static const Color control = {0.181, 0.207, 0.255};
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

static SDL_FRect control_rect(int index) {
    if (index <= CRASH_ROW) return (SDL_FRect){330, 101.0f + index * 44, 188, 32};
    switch (index) {
    case FOLDER_ROW: return (SDL_FRect){330, 478, 117, 34};
    case CLEAR_BUTTON: return (SDL_FRect){454, 478, 64, 34};
    case CRASH_LOGS_BUTTON: return (SDL_FRect){392, 552, 126, 34};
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

static void button(CGContextRef ctx, int index, const char *name, bool cycle, bool enabled) {
    SDL_FRect box = control_rect(index);
    if (focus == index) {
        fill(ctx, (SDL_FRect){box.x - 2, box.y - 2, box.w + 4, box.h + 4}, highlight, 9);
    }
    fill(ctx, box, index == APPLY_BUTTON ? (Color){0.16, 0.30, 0.56} : enabled ? control : card, 7);
    text(ctx, name, box.x + 12, box.y + 7, box.w - 12, 14, index == APPLY_BUTTON, enabled ? primary : secondary);
    if (cycle) text(ctx, "↔", box.x + box.w - 28, box.y + 6, 19, 15, false, secondary);
}

static void draw_controls(CGContextRef ctx) {
    fill(ctx, (SDL_FRect){0, 0, PANEL_WIDTH, PANEL_HEIGHT}, background, 0);
    text(ctx, "Settings", 24, 22, 360, 29, true, primary);
    text(ctx, "Display, input, and diagnostics", 25, 70, 460, 15, true, secondary);
    fill(ctx, (SDL_FRect){24, 94, 512, 360}, card, 12);
    for (int i = PACE_ROW; i <= CRASH_ROW; i++) {
        SDL_FRect box = control_rect(i);
        text(ctx, labels[i], 42, box.y + 7, 255, 16, false, primary);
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

    if (error) text(ctx, error, 25, 614, 512, 13, false, warning);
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

bool settings_window_open(SDL_Window *parent, const DesktopConfig *current, bool crash_recording_full) {
    if (panel) return SDL_RaiseWindow(panel);
    char *pack = current->texture_pack ? SDL_strdup(current->texture_pack) : NULL;
    if (current->texture_pack && !pack) return SDL_SetError("Could not copy the texture pack path");
    draft = *current;
    draft.texture_pack = pack;
    focus = APPLY_BUTTON;
    recording_full = crash_recording_full;
    error = NULL;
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
    case CLEAR_BUTTON: settings_window_folder(NULL); break;
    case CRASH_LOGS_BUTTON: return SETTINGS_OPEN_CRASH_LOGS;
    case DEBUG_TOOLS_BUTTON: return SETTINGS_OPEN_DEBUG_TOOLS;
    case CANCEL_BUTTON: return SETTINGS_CANCEL;
    case APPLY_BUTTON: return SETTINGS_APPLY;
    }
    draw();
    return SETTINGS_NONE;
}

DesktopSettingsAction settings_window_event(const SDL_Event *event, bool dialog_pending) {
    if (event->type == SDL_EVENT_WINDOW_EXPOSED || event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) draw();
    if (dialog_pending) return SETTINGS_NONE;
    if (event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) return SETTINGS_CANCEL;
    if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
        switch (event->key.scancode) {
        case SDL_SCANCODE_ESCAPE: return SETTINGS_CANCEL;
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
            if (focus <= CRASH_ROW) return activate(focus, event->key.scancode == SDL_SCANCODE_LEFT ? -1 : 1);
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
        if (!SDL_GetWindowSize(panel, &width, &height) || width <= 0 || height <= 0) return SETTINGS_NONE;
        SDL_FPoint point = {event->button.x * PANEL_WIDTH / width, event->button.y * PANEL_HEIGHT / height};
        for (int i = 0; i < CONTROL_COUNT; i++) {
            SDL_FRect box = control_rect(i);
            if (SDL_PointInRectFloat(&point, &box)) {
                focus = i;
                return activate(i, 1);
            }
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
    draw();
}

void settings_window_close(void) {
    if (panel_renderer) SDL_DestroyRenderer(panel_renderer);
    if (panel) SDL_DestroyWindow(panel);
    panel_renderer = NULL;
    panel = NULL;
    SDL_free(draft.texture_pack);
    draft.texture_pack = NULL;
}
