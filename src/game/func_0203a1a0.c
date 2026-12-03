/* Converted from lsw2-cpp (func_0203a1a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// The object reached through the pointer at obj+0x10 owns a vtable of its own;
// only the method at slot 0x38 is observed here.
/* Lowered decl-only C++ vtable class C3A1A0Target to DS_VCALL */

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_0203a1a0(ds_ptr obj) {
    func_0203a438(obj);

    switch (DS_FIELD_R(u8, obj, 0xd)) {
        case 0: {
            s32 flags = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, obj, 4), 0x1b8);
            if (flags & 0x800) {
                u8 *q = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
                u8 *q2;
                void *res;
                if (q != 0) {
                    q -= 4;
                }
                if (q != 0) {
                    DS_FIELD_R(ds_ptr, obj, 4)->action(0x1a, 1, 1, 0);
                    q2 = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
                    if (q2 != 0) {
                        q2 -= 4;
                    }
                    ((ds_ptr) q2)->unknown38(DS_FIELD_R(ds_ptr, obj, 4));
                    if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x5da) == DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
                        q2 = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
                        if (q2 != 0) {
                            q2 -= 4;
                        }
                        res = func_020aa8f0(func_020aaeb4(), q2 + 0xb0, 1, 0, 0xff, 0);
                    } else {
                        res = 0;
                    }
                    DS_FIELD_W(ds_ptr, obj, 0x20, res);
                    DS_FIELD_W(u8, obj, 0xd, 1);
                    return;
                }
            }
            DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6ba, 0);
            DS_FIELD_R(u8, obj, 0xc) |= 1;
            return;
        }
        case 1: {
            u8 *p = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
            u8 *q = p;
            if (p != 0) {
                q = p - 4;
            }
            if (q == 0) {
                DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6ba, 0);
                DS_FIELD_R(u8, obj, 0xc) |= 1;
            }
            {
                u8 *r = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
                u8 *s = r;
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
                    u8 *t = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
                    if (t != 0) {
                        t -= 4;
                    }
                    func_02006b74(DS_FIELD_R(ds_ptr, obj, 4), *(Vec3 *) ((u8 *) DS_FIELD_R(ds_ptr, t, 0x34) + 4));
                } else {
                    u8 *t = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
                    if (t != 0) {
                        t -= 4;
                    }
                    func_02006b74(DS_FIELD_R(ds_ptr, obj, 4), *(Vec3 *) (t + 0xb0));
                }
            }
            {
                u8 *t = (u8 *) DS_FIELD_R(ds_ptr, obj, 0x10);
                if (t != 0) {
                    t -= 4;
                }
                func_02018200(DS_FIELD_R(ds_ptr, obj, 4), t, 0);
            }
            return;
        }
        case 4: {
            void *p = DS_FIELD_R(ds_ptr, obj, 0x20);
            if (p != 0) {
                func_020aa7c0(func_020aaeb4(), p);
            }
            DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6ba, 0);
            DS_FIELD_R(ds_ptr, obj, 4)->action(0, 1, 1, 0);
            DS_FIELD_R(u8, obj, 0xc) |= 1;
            return;
        }
        default:
            return;
    }
}
