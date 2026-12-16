/* Converted from lsw2-cpp (func_0208477c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0208477c: draws one line of a multi-line text block into a two-tile-row
 * slot of a tilemap text layer.
 *
 * 1. If no string is pending (cur == NULL) and ids remain (index < count),
 *    fetch text id base + index via func_02066708 (copies it into a shared
 *    buffer, NULL if missing).  With colour_codes set, reset the text colour
 *    (func_0206574c arg1; -2 leaves arg2 unchanged) and parse a leading "^n"
 *    prefix: "^1" selects colour 9, any other "^n" colour 6.
 * 2. Map arg1 to a row in a 16-row ring (minus 3) and fill tilemap rows
 *    row*2 and row*2+1, columns 0..0x20, with 0 (func_020660e4 = DMA fill).
 * 3. Return early if skip_draw is set.
 * 4. Without colour_codes and once more than two ids were fetched, cut the
 *    text at LINE_WIDTH (func_020658e4), copy that piece, and justify it:
 *    spread the spare width (LINE_WIDTH - func_02065840 width) evenly over
 *    the spaces by inserting PAD_GLYPH after each space, then draw it centred
 *    at CENTRE_X.  A piece ending at '\n' is drawn unpadded, left-aligned at
 *    LEFT_X.  Otherwise hand the text to func_02065af8, which draws the next
 *    wrapped piece centred and advances cur itself (no character limit).
 * 5. Count the drawn line and drop cur once the string is used up.
 */

typedef struct Self {
    u8 pad0[0xCD8];
    u8 font[0x48];
    s32 count;
    s32 base;
    s32 draw_count;
    s32 index;
    ds_ptr cur;
    u8 pad1[0xEB8 - 0xD34];
    u8 skip_draw;
    u8 pad2;
    u8 colour_codes;} Self;

enum {
    COLOUR_KEEP       = -2,
    COLOUR_DEFAULT    = 0x0,
    COLOUR_CODE_1     = 0x9,
    COLOUR_CODE_OTHER = 0x6,
    MAP_LAST_COLUMN   = 0x20,
    LINE_WIDTH        = 0xB8,
    CENTRE_X          = 0x80,
    LEFT_X            = 0x26,
    PAD_GLYPH         = 0xC6,
    ALIGN_LEFT        = 0,
    ALIGN_CENTRE      = 1,
};

static inline u32 row_of(s32 n) {
    return ((n & 0xF) - 3) & 0xF;
}

void func_0208477c(ds_ptr self_va, s32 arg1) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    ds_ptr font;
    ds_ptr mark;
    ds_ptr char_budget_va;
    ds_ptr line_va;
    ds_ptr justified_va;
    u8 *line;
    u8 *justified;
    u32 row;
    u32 tile;
    u8 *text;
    ds_ptr line_end;
    ds_ptr str;

    /* ARM: font = sl + 0xd8 + 0xc00 = self_va + 0xcd8 (offset of Self.font). */
    font = (ds_ptr)(self_va + 0xCD8);
    mark = ds_stack_mark();
    char_budget_va = ds_stack_alloc(4);
    line_va        = ds_stack_alloc(0x40);
    justified_va   = ds_stack_alloc(0xC0);
    line      = DS_PTR(u8, line_va);
    justified = DS_PTR(u8, justified_va);
    *DS_PTR(s32, char_budget_va) = 0x7FFFFFFF;

    if (self->cur == 0 && self->index < self->count) {
        self->cur = game_text_decode_string(self->base + self->index);
        if (self->colour_codes) {
            func_0206574c(font, COLOUR_DEFAULT, COLOUR_KEEP);
            text = DS_PTR(u8, self->cur);
            if (text[0] == '^') {
                if (text[1] == '1') {
                    func_0206574c(font, COLOUR_CODE_1, COLOUR_KEEP);
                } else {
                    func_0206574c(font, COLOUR_CODE_OTHER, COLOUR_KEEP);
                }
                self->cur += 2;
            }
        }
        self->index++;
    }
    row         = row_of(arg1);
    tile        = row * 64;
    func_020660e4(font, 0, row * 2, MAP_LAST_COLUMN, 0);
    func_020660e4(font, 0, row * 2 + 1, MAP_LAST_COLUMN, 0);
    if (self->skip_draw) {
        ds_stack_restore(mark);
        return;
    }
    if (!self->colour_codes && self->index > 2) {
        u32 space_count = 0;
        s32 align       = ALIGN_CENTRE;
        s32 x;
        x        = CENTRE_X;
        line_end = func_020658e4(font, self->cur, LINE_WIDTH);
        if (line_end != 0) {
            u32 line_len = (u32)line_end - self->cur;
            u32 i;
            u32 pad_per_space;
            func_0205e6e0((s32)line_va, (s32)self->cur, (s32)line_len);
            line[line_len] = 0;
            for (i = 0; i < line_len; i++) {
                if (line[i] == ' ') {
                    space_count++;
                }
            }
            pad_per_space = (u32) (LINE_WIDTH - func_02065840(font, line_va)) / space_count;
            self->cur     = line_end;
            if (*DS_PTR(u8, line_end) == ' ' || *DS_PTR(u8, line_end) == '\n') {
                self->cur++;
            }
            if (*DS_PTR(u8, line_end) == '\n') {
                x     = LEFT_X;
                align = ALIGN_LEFT;
            }
            if (align == ALIGN_CENTRE && pad_per_space != 0) {
                u8 *dst = justified;
                u32 k;
                for (k = 0; k < line_len; k++) {
                    u8 c   = line[k];
                    *dst++ = c;
                    if (c == ' ') {
                        u32 j;
                        for (j = 0; j < pad_per_space; j++) {
                            *dst++ = PAD_GLYPH;
                        }
                    }
                }
                *dst = 0;
                str = justified_va;
            } else {
                str = line_va;
            }
        } else {
            str = self->cur;
        }
        func_02065be8(font, tile + 1, x, row * 16, str, align);
    } else {
        func_02065af8(font, tile + 1, CENTRE_X, row * 16, LINE_WIDTH,
                      ds_host_to_va(&self->cur), 1, char_budget_va);
    }
    self->draw_count++;
    if (*DS_PTR(u8, self->cur) == 0) {
        self->cur = 0;
    }
    ds_stack_restore(mark);
}
