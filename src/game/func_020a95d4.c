/* Converted from lsw2-cpp (func_020a95d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020a95d4 (96 bytes).
 * Names and types are inferred from the binary.
 */
void func_020a95d4(ds_ptr arg0, s8 arg1, s32 arg2) {
    volatile s16 sp2;
    volatile s16 sp0;

    DS_FIELD_W(s8, arg0, 0x30C, arg1);
    if ((arg0 + 0x310) != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(s32, arg0, 0x310, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, arg0, 0x314, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, arg0, 0x318, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    }
    DS_FIELD_W(s32, arg0, 0x200, 0);
    DS_FIELD_W(s16, arg0, 0x31C, 0);
    sp2                           = 0;
    sp0                           = 0;
    DS_FIELD_W(s32, arg0, 0x204, arg2);
}
