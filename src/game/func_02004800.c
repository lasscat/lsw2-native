/* Converted from lsw2-cpp (func_02004800) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity04800 to DS_VCALL */

void func_02004800(ds_ptr obj) {
    u16 a = DS_FIELD_R(u16, obj, 0x6ea);
    if (a == 0x32) {
        if (DS_FIELD_R(u16, obj, 0x180) != 2) {
            goto body;
        }
    }
    if (a != 0x4b) {
        return;
    }
    if (DS_FIELD_R(u16, obj, 0x180) == 3) {
        return;
    }
body:

    DS_FIELD_W(u16, obj, 0x6e8, 0xfa);
    DS_FIELD_W(u16, obj, 0x6ec, 0xfa);
    DS_FIELD_W(u16, obj, 0x6ee, 0xfa);
    DS_FIELD_W(u16, obj, 0x6f0, 0xfa);

    u16 v      = DS_FIELD_R(u16, obj, 0x6ea);
    ds_ptr res = func_0208dad8(v);
    DS_VCALL(obj, 0x30u, void (*)(ds_ptr, s32, s32), obj, DS_FIELD_R(u16, res, 0), 0);
    DS_VCALL(obj, 0x34u, void (*)(ds_ptr, s32), obj, 1);

    u8 idx  = DS_FIELD_R(u8, obj, 0x6bb);
    u16 val = DS_FIELD_R(u16, DS_ADDR(data_020ef57c), (u32)idx * 0x18u);
    if (val == 0x276) {
        return;
    }

    u8 flags = DS_FIELD_R(u8, obj, 0x6c4);
    s32 arg  = 0;
    if (flags & 2) {
        if (!(flags & 1)) {
            arg = 9;
        }
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, arg, 1, 1, 0);
}
