/* Converted from lsw2-cpp (func_020662d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020662d8(ds_ptr arg0, ds_ptr arg1_va, s32 arg2, ds_ptr arg3_va, s32 arg4) {
    u32 *arg1 = (arg1_va != 0u) ? DS_PTR(u32, arg1_va) : NULL;
    u16 *arg3 = (arg3_va != 0u) ? DS_PTR(u16, arg3_va) : NULL;
    s32 size;

    if (arg2-- == 0) {
        return;
    }
    do {
        s32 words;
        s32 cnt;
        u32 *src;

        size  = DS_FIELD_R(s32, arg0, 0x28);
        src   = DS_PTR(u32, (u32) (((u32) (*arg3 & 0x3ffu) * (u32) size) + (u32) arg4));
        words = size / 4;
        cnt   = words - 1;
        if (words != 0) {
            do {
                *arg1++ = *src++;
            } while (cnt--);
        }
        if (*arg3 & 0x400) {
            func_02066238(arg0, ds_host_to_va((const void *) ((u8 *) arg1 - DS_FIELD_R(s32, arg0, 0x28))));
        }
        arg3 += DS_FIELD_R(s32, arg0, 0x24);
    } while (arg2--);
}
