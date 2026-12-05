/* Converted from lsw2-cpp (func_02063d0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// The manager instance lives in the ROM's BSS; its vptr is installed at
// runtime, so the object is only referenced here, never constructed.
/* Lowered decl-only C++ vtable class Manager63D0C to DS_VCALL */

ds_ptr func_02063d0c(ds_ptr selfp, ds_ptr a, ds_ptr b, u8 c, ds_ptr d, s32 e) {
    u32 mask = (u32)e;
    ds_ptr m;
    DS_FIELD_W(u32, selfp, 0x0u, 0u);
    DS_FIELD_W(u32, selfp, 0x4u, DS_FIELD_R(u32, a, 0x0u));
    DS_FIELD_W(u32, selfp, 0x8u, DS_FIELD_R(u32, a, 0x4u));
    DS_FIELD_W(u32, selfp, 0xcu, DS_FIELD_R(u32, a, 0x8u));
    DS_FIELD_W(u32, selfp, 0x10u, DS_FIELD_R(u32, b, 0x0u));
    DS_FIELD_W(u32, selfp, 0x14u, DS_FIELD_R(u32, b, 0x4u));
    DS_FIELD_W(u32, selfp, 0x18u, DS_FIELD_R(u32, b, 0x8u));
    DS_FIELD_W(u8, selfp, 0x1cu, c);
    DS_FIELD_W(u8, selfp, 0x1du, (u8)mask);
    if (mask != 0u) {
        DS_FIELD_W(ds_ptr, selfp, 0x0u, (ds_ptr)func_02063c54(DS_ADDR(data_02104434), (s32)mask, (s32)d));
    } else {
        /* ARM leaves r1 holding `a` when calling func_020b9584(d, a). */
        DS_FIELD_W(ds_ptr, selfp, 0x0u, func_020b9584((u16)d, a));
    }
    m = DS_ADDR(data_02104434);
    DS_VCALL(m, 0x08u, void (*)(ds_ptr, ds_ptr), m, selfp);
    return selfp;
}
