/* Converted from lsw2-cpp (func_02064998) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 x;
    s16 y;} Point;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;} Rect;

s32 func_02064998(s32 unused, s32 pt, ds_ptr rects_va, s32 count, ds_ptr out_va) {
    Rect *rects = (rects_va != 0u) ? DS_PTR(Rect, rects_va) : NULL;
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    s32 i;

    for (i = 0; count != 0; count--, i++, rects++) {
        u16 px = pt.x;
        u16 py = pt.y;
        u16 rh = rects->h;
        u16 rw = rects->w;
        u16 rx = rects->x;
        u16 ry = rects->y;
        if (px >= rx && px < rx + rw && py >= ry && py < ry + rh) {
            *out = i;
            return 1;
        }
    }
    *out = -1;
    return 0;
}
