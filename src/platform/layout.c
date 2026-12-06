#include "desktop.h"

ScreenRects desktop_screen_rects(ScreenLayout layout, ScreenScale scaling, int width, int height,
                                bool widescreen) {
    ScreenRects rects = {0};
    if (width <= 0 || height <= 0) return rects;
    const float top_width = widescreen ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH;
    float content_width = top_width;
    if (layout == LAYOUT_SIDE_BY_SIDE) content_width += DS_SCREEN_WIDTH;
    if (layout == LAYOUT_BOTTOM_ONLY) content_width = DS_SCREEN_WIDTH;
    int content_height = DS_SCREEN_HEIGHT * (layout == LAYOUT_STACKED ? 2 : 1);
    float scale_x = (float)width / content_width, scale_y = (float)height / content_height;
    float scale = scale_x < scale_y ? scale_x : scale_y;
    if (scaling == SCALE_INTEGER && scale >= 1.0f) scale = (float)(int)scale;
    float x = (width - content_width * scale) / 2.0f;
    float y = (height - content_height * scale) / 2.0f;
    if (scaling == SCALE_INTEGER && scale >= 1.0f) {
        x = (float)(int)x;
        y = (float)(int)y;
    }
    const float screen_height = DS_SCREEN_HEIGHT * scale;
    if (layout != LAYOUT_BOTTOM_ONLY) {
        rects.top = (SDL_FRect){x, y, top_width * scale, screen_height};
    }
    if (layout != LAYOUT_TOP_ONLY) {
        rects.bottom = (SDL_FRect){x, y, DS_SCREEN_WIDTH * scale, screen_height};
        if (layout == LAYOUT_STACKED) {
            rects.bottom.x += (top_width - DS_SCREEN_WIDTH) * scale / 2.0f;
            rects.bottom.y += screen_height;
        }
        if (layout == LAYOUT_SIDE_BY_SIDE) rects.bottom.x += rects.top.w;
    }
    return rects;
}

bool desktop_touch(const ScreenRects *rects, float x, float y, PlatformInput *input) {
    const SDL_FRect *bottom = &rects->bottom;
    input->touch_down = x >= bottom->x && x < bottom->x + bottom->w &&
                        y >= bottom->y && y < bottom->y + bottom->h;
    if (input->touch_down) {
        int px = (int)((x - bottom->x) * DS_SCREEN_WIDTH / bottom->w);
        int py = (int)((y - bottom->y) * DS_SCREEN_HEIGHT / bottom->h);
        input->touch_x = (u16)(px < DS_SCREEN_WIDTH ? px : DS_SCREEN_WIDTH - 1);
        input->touch_y = (u16)(py < DS_SCREEN_HEIGHT ? py : DS_SCREEN_HEIGHT - 1);
    }
    return input->touch_down;
}
