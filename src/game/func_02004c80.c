/* Converted from lsw2-cpp (func_02004c80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: the observed vtable slots of the objects handled here.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Obj4C80 to DS_VCALL */

void func_02004c80(ds_ptr arg0, ds_ptr arg1_va) {
    ds_ptr other = DS_FIELD_R(ds_ptr, arg1_va, 0);
    u16 kind = DS_FIELD_R(u16, other, 0xc);
    if (kind != 1 && kind != 2) {
        return;
    }
    if (arg0 == other) {
        return;
    }
    if (func_02006af8(arg0, DS_VCALL(other, 0x08u, s32 (*)(ds_ptr), other)) != 0) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x2a7) == 0 && DS_FIELD_R(u8, arg0, 0x27f) == 0) {
        func_020b95bc(92, (s32)arg0);
    }
    func_02006b44(arg0, DS_VCALL(other, 0x08u, s32 (*)(ds_ptr), other));
    if (DS_FIELD_R(u16, arg0, 0xc) == 1 && DS_FIELD_R(u16, other, 0xc) == 1) {
        if (func_0204a880(arg0 + 0xce + 0x500) == 0) {
            return;
        }
    }
    if (func_0204a880(arg0 + 0xce + 0x500) != 0) {
        goto alt;
    }
    if (func_0204a880(other + 0xce + 0x500) != 0) {
        goto alt;
    }
    if (DS_FIELD_R(u8, arg0, 0x6bb) == 55) {
        goto alt;
    }
    s32 arg = DS_VCALL(arg0, 0x44u, s32 (*)(ds_ptr), arg0);
    DS_VCALL(other, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), other, arg0, arg, 12);
    return;
alt:
    {
        u32 idx = DS_FIELD_R(u16, arg0, 0x182) - 36;
        u8 val = *DS_PTR(u8, DS_ADDR(data_020f6bb1) + (u32)(DS_FIELD_R(u8, arg0, 0x6c3) * 36));
        if (idx <= 2) {
            val = 7;
        }
        s32 arg = DS_VCALL(arg0, 0x44u, s32 (*)(ds_ptr), arg0);
        DS_VCALL(other, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), other, arg0, arg, val);
    }
}
