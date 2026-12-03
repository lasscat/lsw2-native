/* Converted from lsw2-cpp (func_020081f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020081f0(ds_ptr obj_va) {
    s32 *obj = (obj_va != 0u) ? DS_PTR(s32, obj_va) : NULL;
    s32 i;
    *(s32 *) ((u8 *) obj + 0x18) = -1;
    for (i = 0; i < 2; i++) {
        obj[4 + i] = 0;
        obj[i]     = 0;
    }
    if (*(u16 *) DS_ADDR(data_021019c0) == 0) {
        *(u16 *) DS_ADDR(data_021019c0) = func_02007f58();
    }
    return obj;
}
