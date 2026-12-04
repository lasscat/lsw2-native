/* Converted from lsw2-cpp (func_020ba104) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ba104(ds_ptr arg0_va) {
    u8 temp_r2;

    temp_r2 = DS_FIELD_R(u8, arg0_va, 0);
    if ((u32) temp_r2 < 2u) {
        func_0205e6e0((s32) (arg0_va + 0xCu), (s32) (DS_ADDR(data_021009a8) + ((u32) temp_r2 << 5)), 0x20);
        return;
    }
    if ((u32) temp_r2 >= 7u) {
        return;
    }
    func_020ba140(arg0_va);
}
