/* Converted from lsw2-cpp (func_0201a8bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201a8bc(ds_ptr arg0) {
    s32 var_r1;
    s32 temp_r5;
    u32 temp_r0;

    temp_r0 = (u32) (DS_FIELD_R(s32, arg0, 0x10) << 0x16) >> 0x1E;
    if ((temp_r0 != 1) && (temp_r0 != 3)) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x10, (s32) (DS_FIELD_R(s32, arg0, 0x10) & ~0x300));
    temp_r5                               = func_020608fc(arg0 + 0x10);
    func_0206090c(arg0 + 0x10, 0);
    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        var_r1 = 0;
    } else if (DS_FIELD_R(s32, arg0, 8) & 0x80000000) {
        var_r1 = 0;
    } else {
        var_r1 = 1;
    }
    func_020609ac(temp_r5, var_r1);
}
