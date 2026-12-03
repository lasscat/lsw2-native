/* Converted from lsw2-cpp (func_0205c924) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205c924(ds_ptr arg0_va, ds_ptr arg1_va) {
    u8 *arg0 = (arg0_va != 0u) ? DS_PTR(u8, arg0_va) : NULL;
    u32 *arg1 = (arg1_va != 0u) ? DS_PTR(u32, arg1_va) : NULL;
    s32 i;
    s32 flag;

    for (i = 0; i < 2; i++) {
        if (i != 0 || arg0[0x2f] == 0) {
            flag = (arg1[8 + i] != 0) ? 1 : 0;
            if (flag != 0) {
                func_02008288((s32) (arg1 + 4), i, 0);
            }
        }
    }
}
