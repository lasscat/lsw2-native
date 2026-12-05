/* Converted from lsw2-cpp (func_0205a7d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 (*fn_t)(ds_ptr, s32, s32);

s32 func_0205a7d4(ds_ptr p, s32 a1, s32 a2) {
    s32 n;
    ds_ptr q;
    ds_ptr fn_va;
    s32 ret;

    n = DS_FIELD_R(s32, p, 0x28);
    q = (ds_ptr)((u32)p + (u32)(n >> 1));
    if (n & 1) {
        ds_ptr ip = (ds_ptr)DS_FIELD_R(s32, q, 0);
        ds_ptr idx = (ds_ptr)DS_FIELD_R(s32, p, 0x24);
        fn_va = DS_FIELD_R(ds_ptr, (ds_ptr)((u32)ip + (u32)idx), 0);
    } else {
        fn_va = DS_FIELD_R(ds_ptr, p, 0x24);
    }
    /* The ARM has no direct bl: the call is an indirect blx through r3. */
    ret = DS_ICALL(fn_va, fn_t, q, a1, a2);
    return (u8)(DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, p, 0), ret) >> ((a1 & 1) * 4)) & 0xf;
}
