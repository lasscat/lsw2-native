/* Converted from lsw2-cpp (func_020abe14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020abe14(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    ds_ptr p = 0u;

    if (func_0201c9e8((ds_ptr)arg2) != 0u) {
        p = (ds_ptr)func_020abf08(arg0, arg2);
    }
    if (p != 0u) {
        return (ds_ptr)func_020abda4((s32)p, 1);
    }
    p = func_0205e80c(0x20u, 0u, 4);
    if (p != 0u) {
        p = func_020abc9c(p, arg1, arg2);
    }
    DS_VCALL(arg0, 0x08u, void (*)(ds_ptr, ds_ptr), arg0, p);
    return (ds_ptr)func_020abda4((s32)p, 0);
}
