/* Converted from lsw2-cpp (func_02026f00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02026f00(ds_ptr arg0) {
    s32 sp0[9];
    s32 *temp_r4;
    s32 temp_r2_2;
    s32 var_r1;
    void *temp_r1;
    void *p;
    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        var_r1 = DS_FIELD_R(u8, arg0, 0xAE);
    } else {
        var_r1 = -1;
    }
    if (var_r1 != 3) {
        return;
    }
    temp_r4 = DS_FIELD_R(ds_ptr, arg0, 0xB4);
    p       = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x2C);
    *temp_r4 &= ~2;
    temp_r2_2 = ((s32) DS_FIELD_R(u16, p, 0x220) >> 4) * 2;
    func_020c8228(sp0, *((s16 *) (DS_ADDR(data_020f88c4) + (temp_r2_2 * 2))),
                  *((s16 *) (DS_ADDR(data_020f88c4) + ((temp_r2_2 + 1) * 2))));
    temp_r1 = (void *) ((s8 *) temp_r4 + 0x28);
    func_020c8260(sp0, temp_r1, temp_r1);
}
