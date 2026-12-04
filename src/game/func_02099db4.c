/* Converted from lsw2-cpp (func_02099db4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02099db4(ds_ptr arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 *p;
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe6d0));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s32, arg0, 8, arg2);
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    DS_FIELD_W(s32, arg0, 0x10, arg4);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ffa38));
    func_020534e0(arg0 + 0x28);
    func_020534e0(arg0 + 0x30);
    func_0206d4d0(arg0 + 0x38, 1, 0, 2, 3);
    DS_FIELD_W(s8, arg0, 0xa8, 0);
    DS_FIELD_W(s32, arg0, 0xc0, 0);
    DS_FIELD_W(s32, arg0, 0xc4, 0);
    DS_FIELD_W(s8, arg0, 0xc8, 0);
    p                            = DS_PTR(s32, arg0 + 0xd4);
    do {
        *p++ = 0;
    } while (p < DS_PTR(s32, arg0 + 0xe4));
    return arg0;
}
