/* Converted from lsw2-cpp (func_0205151c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// The vtable address point of this class is 0x020fd1d0.
/* Lowered decl-only C++ vtable class Mover to DS_VCALL */

ds_ptr func_0205151c(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();

    /* ARM frame: b at sp+0x14, a at sp+0x20, both 12-byte fixed-point triples. */
    ds_ptr b_va = ds_stack_alloc(12);
    ds_ptr a_va = ds_stack_alloc(12);

    s32 t0 = DS_FIELD_R(s16, self, 0x0) << 12;
    s32 t1 = DS_FIELD_R(s16, self, 0x2) << 12;
    s32 t2 = DS_FIELD_R(s16, self, 0x4) << 12;
    DS_FIELD_W(s32, a_va, 0x0, t0);
    DS_FIELD_W(s32, a_va, 0x4, t1);
    DS_FIELD_W(s32, a_va, 0x8, t2);

    s32 u0 = DS_FIELD_R(u16, self, 0x8) << 12;
    s32 u1 = DS_FIELD_R(u16, self, 0xa) << 12;
    s32 u2 = DS_FIELD_R(u16, self, 0xc) << 12;
    DS_FIELD_W(s32, b_va, 0x0, u0);
    DS_FIELD_W(s32, b_va, 0x4, u1);
    DS_FIELD_W(s32, b_va, 0x8, u2);

    ds_ptr obj = func_0205e80c(0x1d8u, 0u, 4);
    if (obj != 0) {
        obj = func_0201cba8(obj, 0x800, (s32)b_va,
                            (s8)DS_FIELD_R(u8, self, 0xe),
                            DS_FIELD_R(u8, self, 0x10),
                            DS_FIELD_R(u8, self, 0x11),
                            DS_FIELD_R(u8, self, 0x12),
                            DS_FIELD_R(u8, self, 0x13),
                            0);
    }

    /* receiver = obj (r0), second arg = &a (r1); vtable slot byte offset 0x38. */
    DS_VCALL(obj, 0x38u, void (*)(ds_ptr, s32), obj, (s32)a_va);

    ds_stack_restore(mark);
    return obj;
}
