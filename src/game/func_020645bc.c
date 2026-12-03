/* Converted from lsw2-cpp (func_020645bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_020645bc(ds_ptr arg0_va) {
    u8 *arg0 = (arg0_va != 0u) ? DS_PTR(u8, arg0_va) : NULL;
    s16 sp[4];
    u32 temp_r0;

    temp_r0 = (u32) (*arg0 << 0x1F) >> 0x1F;
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (TP_GetUserInfo(sp) == 0) {
        sp[0] = 0x3B6;
        sp[1] = 0x331;
        sp[2] = 0xE35;
        sp[3] = 0x12E6;
    }
    func_020d33bc(sp);
    *arg0 = (*arg0 & ~1) | 1;
    return func_0206463c(arg0);
}
