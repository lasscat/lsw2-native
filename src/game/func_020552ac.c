/* Converted from lsw2-cpp (func_020552ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Obj552AC to DS_VCALL */

void func_020552ac(s32 arg0, ds_ptr arg1, ds_ptr arg2_va, ds_ptr arg3_va, ds_ptr arg4_va, ds_ptr arg5_va) {
    s32 *arg2 = (arg2_va != 0u) ? DS_PTR(s32, arg2_va) : NULL;
    s32 *arg3 = (arg3_va != 0u) ? DS_PTR(s32, arg3_va) : NULL;
    s32 *arg4 = (arg4_va != 0u) ? DS_PTR(s32, arg4_va) : NULL;
    s32 *arg5 = (arg5_va != 0u) ? DS_PTR(s32, arg5_va) : NULL;
    s32 buf[6];
    s32 *p = buf;

    do {
        *p++ = 0;
    } while (p < buf + 6);
    DS_VCALL(arg1, 0x04u, void (*)(ds_ptr, ds_ptr), arg1, buf);
    *arg2 = buf[0] >> (func_0201aaec() + 5);
    *arg3 = buf[1] >> (func_0201aaec() + 5);
    *arg4 = buf[4] >> (func_0201aaec() + 5);
    *arg5 = buf[5] >> (func_0201aaec() + 5);
}
