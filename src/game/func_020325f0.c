/* Converted from lsw2-cpp (func_020325f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity325F0 to DS_VCALL. */
void func_020325f0(ds_ptr self) {
    ds_ptr obj = DS_FIELD_R(ds_ptr, self, 0x4);
    u8 flags;
    u8 idx;
    u16 v;
    s32 r;

    flags = DS_FIELD_R(u8, obj, 0x6c4);
    if ((flags & 4u) == 0u && (flags & 2u) != 0u) {
        func_02004b78(obj, 0x1d);
        DS_FIELD_W(u8, self, 0xC, DS_FIELD_R(u8, self, 0xC) | 1u);
        return;
    }

    if (DS_FIELD_R(u16, obj, 0xC) != 1u) {
        r = func_0202cb44(obj + 0x5e0u);
        DS_FIELD_W(s32, self, 0x10, r);
        if (r != 0) {
            func_02018200(obj, (ds_ptr) r, 0);
        }
    } else {
        s32 h = 0x2aaa;
        s32 u = 0x32000;
        s32 v2 = 0x1e000;
        func_0200ed14((s32) obj, (u16) h, u, v2);
    }

    DS_FIELD_W(s32, obj, 0x8, DS_FIELD_R(s32, obj, 0x8) | 0x200);
    DS_FIELD_W(u16, obj, 0x1A8, DS_FIELD_R(u16, obj, 0x1A8) | 2u);
    DS_FIELD_W(u8, self, 0xD, 0u);

    idx = DS_FIELD_R(u8, obj, 0x6c3);
    /* Table entries are 36 (0x24) bytes wide; halfword at +0 of each entry. */
    v = DS_FIELD_R(u16, DS_ADDR(data_020f6bc2), (u32) idx * 0x24u);
    if ((v & 8u) != 0u) {
        DS_VCALL(obj, 0x24, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x2C, 0, 1, 0);
        if (DS_FIELD_R(ds_ptr, obj, 0x174) == 0u) {
            DS_VCALL(self, 0x18, void (*)(ds_ptr, s32, s32), self, 0xB, 5);
        }
    } else {
        DS_FIELD_W(u8, self, 0xC, DS_FIELD_R(u8, self, 0xC) | 1u);
    }
}
