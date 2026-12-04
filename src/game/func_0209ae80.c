/* Converted from lsw2-cpp (func_0209ae80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209ae80 (0xb8 bytes).
 *
 * Draws a decimal number (clamped to 999) right aligned into a two row tile
 * map held by the object: the digit glyphs live at 0x300 (upper half) and
 * 0x320 (lower half) in the same buffer.
 */
typedef struct {
    u8 pad[0xa4];
    ds_ptr map;} Object;

void func_0209ae80(ds_ptr self_va, u16 value, s32 y, s32 x) {
    Object *self = (self_va != 0u) ? DS_PTR(Object, self_va) : NULL;
    ds_ptr dst;
    s32 offset;
    s32 digit;
    u8 i;

    if (value >= 1000) {
        value = 999;
    }
    offset = (s16) (y / 8) + ((s16) (x / 8) << 5);
    dst    = self->map + (u32)offset * 2u;
    i      = 0;
    do {
        digit = value % 10;
        DS_FIELD_W(u16, dst, (u32)(2 - i) * 2u,
                   DS_FIELD_R(u16, self->map, (u32)(0x300 + digit) * 2u));
        DS_FIELD_W(u16, dst, (u32)(0x22 - i) * 2u,
                   DS_FIELD_R(u16, self->map, (u32)(0x320 + digit) * 2u));
        value = value / 10;
        i++;
    } while (value != 0);
}
