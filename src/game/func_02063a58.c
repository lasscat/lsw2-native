/* Converted from lsw2-cpp (func_02063a58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Sets the s16 at DS_ADDR(data_021043c6) + a0 * 0x32 + a1 * 0xA, then redraws the cell. */
void func_02063a58(s32 a0, s32 a1, s16 a2) {
    DS_FIELD_W(s16, DS_ADDR(data_021043c6), ((u32)a0 * 0x32) + ((u32)a1 * 0xA), *(s16 *) &a2);
    func_02063868(a0, a1);
}
