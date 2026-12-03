/* Converted from lsw2-cpp (func_02063d0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// The manager instance lives in the ROM's BSS; its vptr is installed at
// runtime, so the object is only referenced here, never constructed.
/* Lowered decl-only C++ vtable class Manager63D0C to DS_VCALL */

ds_ptr func_02063d0c(ds_ptr selfp, ds_ptr a, ds_ptr b, u8 c, ds_ptr d, s32 e) {
    u32 mask                      = (u32) e;
    DS_FIELD_W(u32, selfp, 0x0, 0);
    DS_FIELD_W(u32, selfp, 0x4, a[0]);
    DS_FIELD_W(u32, selfp, 0x8, a[1]);
    DS_FIELD_W(u32, selfp, 0xc, a[2]);
    DS_FIELD_W(u32, selfp, 0x10, b[0]);
    DS_FIELD_W(u32, selfp, 0x14, b[1]);
    DS_FIELD_W(u32, selfp, 0x18, b[2]);
    DS_FIELD_W(u8, selfp, 0x1c, c);
    DS_FIELD_W(u8, selfp, 0x1d, mask);
    if (mask != 0) {
        DS_FIELD_W(u32, selfp, 0x0, (u32) func_02063c54(DS_ADDR(data_02104434), mask, d));
    } else {
        DS_FIELD_W(u32, selfp, 0x0, (u32) func_020b9584(d));
    }
    ds_ptr m = DS_ADDR(data_02104434);
    DS_VCALL(m, 0x08u, void (*)(ds_ptr, ds_ptr), m, selfp);
    return selfp;
}
