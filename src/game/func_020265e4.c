/* Converted from lsw2-cpp (func_020265e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020265e4(ds_ptr arg0) {
    void *r10 = arg0;

    if ((*(u16 *)((u8 *)r10 + 0x200 + 0x12) == 0x5E || *(u16 *)((u8 *)r10 + 0x200 + 0x12) == 0x67) &&
        *(u8 *)((u8 *)r10 + 0x226) == 0) {
        func_02012744(r10, *(void **)((char *)arg0 + 0xc4));
        return;
    }
    return;
}
