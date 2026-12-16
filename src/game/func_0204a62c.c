/* Converted from lsw2-cpp (func_0204a62c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity4A62C to DS_VCALL */

void func_0204a62c(ds_ptr arg0, ds_ptr arg1) {
    u8 st;
    u16 r6;
    s32 v;

    if (DS_FIELD_R(u8, arg0, 0x8) != 0) {
        return;
    }
    func_02007408(arg1, 1, 0x4B);
    func_0204a1c4(arg0);

    st = DS_FIELD_R(u8, arg1, 0x6C4);
    v  = 0;
    if (st & 4) {
        v = 11;
    } else if (st & 1) {
        v = 10;
    }
    func_0204a400(arg0, arg1, v);

    if (DS_FIELD_R(u8, arg0, 0x9) != 0 && (DS_FIELD_R(u16, arg0, 0) & 0xF0) != 0) {
        if ((DS_FIELD_R(u8, arg0, 0x9) == 7 && DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg1, 0x298), 0xAE) == 12 &&
             ((u32) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg1, 0x298), 0x7A) << 0x1E) >> 0x1F) != 1) ||
            DS_FIELD_R(u8, arg0, 0x9) == 3 ||
            (DS_FIELD_R(u8, arg0, 0x9) == 1 &&
             (DS_FIELD_R(u8, DS_ADDR(data_020f6bab), DS_FIELD_R(u8, arg1, 0x6C3) * 0x24) == 1 ||
              (DS_FIELD_R(u8, arg1, 0x6C4) & 2) != 0))) {
            DS_FIELD_W(u8, arg0, 0x9, 0);
        }
    }

    r6 = DS_FIELD_R(u16, arg1, 0x182);
    if (DS_FIELD_R(u8, arg0, 0x9) != 0) {
        DS_FIELD_R(u32, arg1, 0x8) |= 0x200;
        func_0204a544(arg0, arg1);
        return;
    }

    if (DS_FIELD_R(u16, arg0, 0) & 0xF0) {
        /* ARM: bl func_020aaeb4, ldrb r1,[r5,#0xc], bl func_020aae08. */
        ds_ptr a = game_camera_get();
        if (func_020aae08((s32)a, (s32)DS_FIELD_R(u8, arg0, 0xC)) == 9) {
            func_0204a804(arg0, arg1);
        } else if (r6 != 6 && r6 != 11) {
            DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 6, 1, 0, 0);
        }
    } else if (r6 == 6 || r6 == 11 || r6 == 1 || r6 == 10 || ((u32) (DS_FIELD_R(u16, arg1, 0x14E) << 0x1E) >> 0x1F) == 1) {
        DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 0, 1, 0, 0);
    }
    DS_VCALL(arg1, 0x38u, void (*)(ds_ptr), arg1);
}
