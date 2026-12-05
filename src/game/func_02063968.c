/* Converted from lsw2-cpp (func_02063968) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Sets one 10-byte cell of the 2x5 table at DS_ADDR(data_021043c4).
 * The cell is {u8, u8, s16, s16, s16, s16}; the row is arg0 * 0x32 bytes,
 * the cell inside the row is arg1 * 0xA bytes.
 */
void func_02063968(s32 a0, s32 a1, u8 a2, s16 a3, s16 a4, s16 a5, u8 a6, ...) {
    s16 v3 = *(s16 *) &a3;
    ds_ptr cell = DS_ADDR(data_021043c4) + (u32) (a0 * 0x32) + (u32) (a1 * 0xA);

    if (v3 != 0x2000) {
        DS_FIELD_W(s16, cell, 0x2, v3);
    }
    DS_FIELD_W(u8, cell, 0x0, a2);
    DS_FIELD_W(u8, cell, 0x1, a6);
    DS_FIELD_W(s16, cell, 0x4, a5);
    if (a5 < 0) {
        DS_FIELD_W(s16, cell, 0x8, DS_FIELD_R(s16, cell, 0x2));
        DS_FIELD_W(s16, cell, 0x6, a4);
    } else {
        DS_FIELD_W(s16, cell, 0x6, DS_FIELD_R(s16, cell, 0x2));
        DS_FIELD_W(s16, cell, 0x8, a4);
    }
}
