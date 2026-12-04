/* Converted from lsw2-cpp (func_0209f494) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0209f494(ds_ptr arg0) {
    u32 temp_r1;

    DS_FIELD_W(ds_ptr, arg0, 0u, DS_ADDR(data_020ffbb8));
    temp_r1 = ((u32)DS_FIELD_R(u16, arg0, 0xB2u) << 31) >> 31;
    if (temp_r1 != 0u) {
        func_0209f590(arg0);
    }
    func_020e47fc(arg0 + 0x74u, 5u, 8u, DS_ADDR(func_0209f19c));
    func_020acb90(arg0);
    return arg0;
}
