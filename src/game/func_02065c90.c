/* Converted from lsw2-cpp (func_02065c90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Font {
    u8 unk0[8];
    u8 height;
    u8 unk9;
    u16 first;
    u16 last;
    u16 unkE;
    ds_ptr offsets;
    ds_ptr widths;
    ds_ptr glyphs;} Font;

typedef struct TextCtx {
    s32 unk0;
    ds_ptr font;
    ds_ptr font2;
    s32 color;
    s32 fill;
    s32 unk14;
    s32 unk18;
    s32 map;
    s32 tiles;
    s32 mapWidth;
    s32 tileSize;
    s32 mode;} TextCtx;

enum {
    MACRO_DEPTH   = 4,     /* nested "@n" macro expansions */
    FILL_NONE     = -1,      /* ctx->fill: start from the existing tiles */
    MODE_8BPP     = 1,       /* ctx->mode: one byte per pixel, else 4bpp */
    WIDE_CODE_MIN = 0xF0, /* first byte of a two-byte code (font2) */
    TILE_PX       = 8,         /* pixels per tile edge */
};

/*
 * Draws text into one tile column (TILE_PX pixels wide) at a time, starting
 * at pixel (x, y) of ctx's tile map, and returns the next free tile number.
 * For each column: buf is filled with ctx->fill (func_020661e4) or loaded
 * from the tiles already under the column (func_020662d8, when fill is
 * FILL_NONE); glyph pixels are drawn into it; then it is written to tile
 * numbers tile, tile + 1, ... and their map entries (func_0206636c).
 * "@n" inserts the 64-byte string data_021046fc[n - '1'] if it is not
 * empty (else "@n" is skipped); codes >= WIDE_CODE_MIN take a second byte
 * and use font2. Glyph pixels are 4-bit, two per byte; non-zero ones are
 * stored as pixel + color.
 */

s32 func_02065c90(ds_ptr ctx_va, s32 tile, s32 x, s32 y, ds_ptr text) {
    TextCtx *ctx = (ctx_va != 0u) ? DS_PTR(TextCtx, ctx_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr buf_va = ds_stack_alloc(0x40u * (u32) sizeof(u32));
    u32 *buf = DS_PTR(u32, buf_va);
    ds_ptr stack[MACRO_DEPTH]; /* macro return points (DS addresses) */
    ds_ptr str;
    s32 inMacro;
    s32 depth = 0;
    ds_ptr map;      /* map entry of the current column */
    s32 tiles;     /* tile graphics base */
    ds_ptr font1;
    s32 cols;
    ds_ptr glyph;
    s32 shift;
    s32 color;
    s32 rows;      /* tiles per column */
    s32 glyphIdx;
    u32 c;

    map   = (ds_ptr) func_0206640c(ctx_va, ctx->map, x, y);
    font1 = ctx->font;
    tiles = ctx->tiles;
    y &= 7;
    rows  = (y + DS_FIELD_R(u8, font1, 8) + 7) >> 3;
    x &= 7;
    color  = ctx->color;
    if (ctx->fill == FILL_NONE) {
        func_020662d8(ctx_va, buf_va, rows, map, tiles);
    } else {
        func_020661e4(ctx_va, buf_va, rows, ctx->fill);
    }
    str     = text;
    inMacro = 0;
    while (DS_FIELD_R(u8, str, 0) != 0 || inMacro != 0) {
        c = DS_FIELD_R(u8, str, 0);
        if (inMacro != 0 && c == 0) {
            str = stack[--depth];
            if (depth == 0) {
                inMacro = 0;
            }
            c = DS_FIELD_R(u8, str, 0);
            if (c == 0) {
                break;
            }
        }
        if (depth < MACRO_DEPTH && c == '@') {
            u32 mi = (u32) (DS_FIELD_R(u8, str, 1) - (u8) '1');
            stack[depth] = (ds_ptr) ((u32) str + 1u);
            if (DS_FIELD_R(u8, DS_ADDR(data_021046fc) + mi * 64u, 0) != 0) {
                str          = DS_ADDR(data_021046fc) + mi * 64u;
                inMacro      = 1;
                stack[depth] = (ds_ptr) ((u32) stack[depth] + 1u);
                depth++;
            } else {
                str = (ds_ptr) ((u32) str + 2u);
                continue;
            }
        }
        c = DS_FIELD_R(u8, str, 0);
        if (c >= WIDE_CODE_MIN) {
            ds_ptr font2 = ctx->font2;
            str = (ds_ptr) ((u32) str + 1u);
            c = (u32) ((u16) (c << 8) | DS_FIELD_R(u8, str, 0));
            glyphIdx = (s32) c - DS_FIELD_R(u16, font2, 0xau);
            font1 = font2;
        } else {
            glyphIdx = (s32) c - DS_FIELD_R(u16, font1, 0xau);
        }
        if (glyphIdx < 0 || glyphIdx > (s32) (DS_FIELD_R(u16, font1, 0xcu) - DS_FIELD_R(u16, font1, 0xau))) {
            glyphIdx = 1;
        }
        glyph = (ds_ptr) (DS_FIELD_R(ds_ptr, font1, 0x18u) +
                          DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, font1, 0x10u) + (u32) glyphIdx * 4u, 0));
        shift = 0;
        cols  = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, font1, 0x14u) + (u32) glyphIdx, 0);
        while (cols--) {
            if (ctx->mode == MODE_8BPP) {
                u8 *dst = (u8 *) buf + y * 8 + x;
                s32 h   = DS_FIELD_R(u8, font1, 8);
                while (h--) {
                    s32 pix;
                    if (shift == 8) {
                        glyph = (ds_ptr) ((u32) glyph + 1u);
                        shift = 0;
                    }
                    pix = (DS_FIELD_R(u8, glyph, 0) >> shift) & 0xF;
                    if (pix != 0) {
                        *dst = (u8) (pix + color);
                    }
                    dst += 8;
                    shift += 4;
                }
            } else {
                s32 odd;
                u8 *dst = (u8 *) buf + (x + y * 8) / 2;
                s32 h   = DS_FIELD_R(u8, font1, 8);
                if (h-- != 0) {
                    odd = x & 1;
                    do {
                        s32 pix;
                        if (shift == 8) {
                            glyph = (ds_ptr) ((u32) glyph + 1u);
                            shift = 0;
                        }
                        pix = (DS_FIELD_R(u8, glyph, 0) >> shift) & 0xF;
                        if (pix != 0) {
                            if (odd == 0) {
                                *dst = (u8) ((*dst & 0xF0) | (pix + color));
                            } else {
                                *dst = (u8) ((*dst & 0xF) | ((pix + color) << 4));
                            }
                        }
                        dst += 4;
                        shift += 4;
                    } while (h--);
                }
            }
            if (++x == TILE_PX) {
                x = 0;
                func_0206636c(ctx_va, buf_va, rows, map, tiles, tile);
                tile += rows;
                map = (ds_ptr) ((u32) map + 2u);
                if (ctx->fill == FILL_NONE) {
                    func_020662d8(ctx_va, buf_va, rows, map, tiles);
                } else {
                    func_020661e4(ctx_va, buf_va, rows, ctx->fill);
                }
            }
        }
        str = (ds_ptr) ((u32) str + 1u);
    }
    if (x > 0) {
        func_0206636c(ctx_va, buf_va, rows, map, tiles, tile);
        tile += rows;
    }
    ds_stack_restore(mark);
    return tile;
}
