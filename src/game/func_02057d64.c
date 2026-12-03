/* Converted from lsw2-cpp (func_02057d64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: the 0x40-byte object is allocated raw and its vtable
// pointer is stored by hand, so only the dispatched slot is named here.
// Declarations only: the original vtable (DS_GLOBAL(u32, data_020ff2a0)) stays in the ROM.
/* Lowered decl-only C++ vtable class Entity57D64 to DS_VCALL */

void func_02057d64(ds_ptr arg0, ds_ptr a_va) {
    u8 *a = (a_va != 0u) ? DS_PTR(u8, a_va) : NULL;
    ds_ptr ent = func_02067080(arg0, a[0], a[1]);
    if (ent == 0) {
        return;
    }
    if (DS_FIELD_R(u16, ent, 0xc) & 3) {
        if (ent == 0) {
            return;
        }
        volatile s32 size;
        if (a[8] == 0) {
            size = -4096;
        } else {
            size = FX_Div(a[8] << 12, 40960);
        }
        func_0202da2c((s32) ent, a[2], a[3], a[4], a[5], a[6], a[7], 1, size);
        return;
    }
    ds_ptr obj = (ds_ptr)func_0205e80c(64, 3, 4);
    if (obj != 0) {
        *(u32 *) obj                = DS_ADDR(data_020ff2a0);
        DS_FIELD_W(u32, obj, 0x10, 0);
        DS_FIELD_W(u32, obj, 0x28, 0);
        DS_FIELD_W(u32, obj, 0x2c, 0);
        DS_FIELD_W(u32, obj, 0x30, 0);
        DS_FIELD_W(u32, obj, 0x34, 0);
        DS_FIELD_W(u32, obj, 0x38, 0);
        DS_FIELD_W(u32, obj, 0x3c, 0);
    }
    DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj);

    volatile s32 size2;
    if (a[8] == 0) {
        size2 = 4096;
    } else {
        size2 = FX_Div(a[8] << 12, 40960);
    }
    func_0207f6b8(obj, (s32) ent, a[4], a[6], a[5], size2, 0, 0, a[2], a[3]);
    func_0207f56c(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8), obj);
}
