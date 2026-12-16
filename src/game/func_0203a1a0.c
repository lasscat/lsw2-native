/* Converted from lsw2-cpp (func_0203a1a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// The object reached through the pointer at obj+0x10 owns a vtable of its own;
// only the method at slot 0x38 is observed here.
/* Lowered decl-only C++ vtable class C3A1A0Target to DS_VCALL */

void func_0203a1a0(ds_ptr obj) {
    ds_ptr child;

    func_0203a438(obj);
    child = DS_FIELD_R(ds_ptr, obj, 4);

    switch (DS_FIELD_R(u8, obj, 0xd)) {
        case 0: {
            s32 flags = DS_FIELD_R(s32, child, 0x1b8);
            if (flags & 0x800) {
                ds_ptr q = DS_FIELD_R(ds_ptr, obj, 0x10);
                ds_ptr q2;
                ds_ptr res;
                if (q != 0) {
                    q -= 4;
                }
                if (q != 0) {
                    DS_VCALL(child, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                             child, 0x1a, 1, 1, 0);
                    q2 = DS_FIELD_R(ds_ptr, obj, 0x10);
                    if (q2 != 0) {
                        q2 -= 4;
                    }
                    DS_VCALL(q2, 0x38u, void (*)(ds_ptr, ds_ptr), q2, child);
                    if (DS_FIELD_R(u8, child, 0x5da) ==
                        DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
                        q2 = DS_FIELD_R(ds_ptr, obj, 0x10);
                        if (q2 != 0) {
                            q2 -= 4;
                        }
                        res = func_020aa8f0((s32) game_camera_get(),
                                            (s32) (q2 + 0xb0u), 1, 0, 0xff, 0);
                    } else {
                        res = 0;
                    }
                    DS_FIELD_W(ds_ptr, obj, 0x20, res);
                    DS_FIELD_W(u8, obj, 0xd, 1);
                    return;
                }
            }
            DS_FIELD_W(u8, child, 0x6ba, 0);
            DS_FIELD_R(u8, obj, 0xc) |= 1;
            return;
        }
        case 1: {
            ds_ptr p = DS_FIELD_R(ds_ptr, obj, 0x10);
            ds_ptr q = p;
            if (p != 0) {
                q = p - 4;
            }
            if (q == 0) {
                DS_FIELD_W(u8, child, 0x6ba, 0);
                DS_FIELD_R(u8, obj, 0xc) |= 1;
            }
            {
                ds_ptr r = DS_FIELD_R(ds_ptr, obj, 0x10);
                ds_ptr s = r;
                s32 flag;
                if (r != 0) {
                    s = r - 4;
                }
                if (DS_FIELD_R(ds_ptr, s, 0x34) != 0) {
                    flag = 1;
                } else {
                    flag = 0;
                }
                if (flag != 0) {
                    ds_ptr t = DS_FIELD_R(ds_ptr, obj, 0x10);
                    if (t != 0) {
                        t -= 4;
                    }
                    ds_ptr pv = DS_FIELD_R(ds_ptr, t, 0x34) + 4u;
                    func_02006b74(child, (ds_vec3) {
                        DS_FIELD_R(s32, pv, 0), DS_FIELD_R(s32, pv, 4),
                        DS_FIELD_R(s32, pv, 8)});
                } else {
                    ds_ptr t = DS_FIELD_R(ds_ptr, obj, 0x10);
                    if (t != 0) {
                        t -= 4;
                    }
                    ds_ptr pv = t + 0xb0u;
                    func_02006b74(child, (ds_vec3) {
                        DS_FIELD_R(s32, pv, 0), DS_FIELD_R(s32, pv, 4),
                        DS_FIELD_R(s32, pv, 8)});
                }
            }
            {
                ds_ptr t = DS_FIELD_R(ds_ptr, obj, 0x10);
                if (t != 0) {
                    t -= 4;
                }
                func_02018200(child, t, 0);
            }
            return;
        }
        case 4: {
            ds_ptr p = DS_FIELD_R(ds_ptr, obj, 0x20);
            if (p != 0) {
                func_020aa7c0(game_camera_get(), p);
            }
            DS_FIELD_W(u8, child, 0x6ba, 0);
            DS_VCALL(child, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                     child, 0, 1, 1, 0);
            DS_FIELD_R(u8, obj, 0xc) |= 1;
            return;
        }
        default:
            return;
    }
}
