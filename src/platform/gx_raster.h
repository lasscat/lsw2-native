#ifndef LSW2_NATIVE_GX_RASTER_H
#define LSW2_NATIVE_GX_RASTER_H

#include "hardware.h"

typedef struct { float sx, sy, iw, zw, rw, gw, bw, sw, tw; } GxScreenVertex;

typedef struct {
    GxScreenVertex sv[10];
    const u32 *texels;
    s32 tex_w, tex_h;
    u32 tex_scale, attr;
    int n, y0, y1;
    bool translucent;
    u8 rep_s, rep_t, flip_s, flip_t, alpha_tex;
} GxRasterPoly;

/* This scalar layout is shared with the Metal compute shader. */
typedef struct {
    u32 disp, flags, aref, clear_color;
    float clear_depth;
    s32 x0, x1, width, height;
    u32 toon[32];
} GxRasterState;

typedef bool (*GxRasterBackend)(const GxRasterState *state, const GxRasterPoly *polys,
                                int count, u32 *output);
bool ds_gx_set_scale(int scale);
bool ds_gx_set_render_mode(int scale, bool wide);
void ds_gx_set_backend(GxRasterBackend render);
void ds_gx_invalidate_textures(void);

#endif
