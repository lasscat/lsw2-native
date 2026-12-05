/* Converted from lsw2-cpp (func_0201fc2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (slot 0x24). */

void func_0201fc2c(ds_ptr obj, ds_ptr arg1) {
    u16 kind = DS_FIELD_R(u16, obj, 0x212);
    int flag = 0;

    if (kind == 0xb1) {
        u16 v = DS_FIELD_R(u16, arg1, 0x6e8);
        if (v != 0xfa) {
            ds_ptr res = func_0208dad8(v);
            /* ldrb r0,[r1,r2,lsl#4] : 16-byte stride table at data_020f03b2. */
            u8 expected = DS_FIELD_R(u8, DS_ADDR(data_020f03b2) + (u32)kind * 16u, 0);
            if (DS_FIELD_R(u8, res, 0x20) == expected) {
                flag = 1;
            }
        }
    }
    if (flag == 0) {
        return;
    }

    u8 state = DS_FIELD_R(u8, obj, 0x1bc);
    if ((u8)(state + 0xffu) <= 1) { /* state == 1 or 2 */
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 0);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x7a, 0, 1, 0);
        DS_FIELD_W(ds_ptr, obj, 0x21c, (ds_ptr)func_02017800((s32)obj, 0));
        ds_ptr child = DS_FIELD_R(ds_ptr, obj, 0x21c);
        DS_VCALL(child, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), child, 0x56, 0, 1, 0);
        DS_FIELD_W(u8, obj, 0x1bc, 3);
    } else if ((u8)(state + 0xfcu) <= 1) { /* state == 4 or 5 */
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 1);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 1);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x7a, 0, 1, 1);
        DS_FIELD_W(ds_ptr, obj, 0x21c, (ds_ptr)func_02017800((s32)obj, 0));
        ds_ptr child = DS_FIELD_R(ds_ptr, obj, 0x21c);
        DS_VCALL(child, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), child, 0x56, 0, 1, 1);
        DS_FIELD_W(u8, obj, 0x1bc, 6);
    }
}
