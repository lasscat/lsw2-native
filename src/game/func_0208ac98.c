/* Converted from lsw2-cpp (func_0208ac98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208ac98(ds_ptr arg0_va) {
    u32 i;
    ds_ptr o_va;

    i = 0;
    do {
        o_va = DS_FIELD_R(ds_ptr, arg0_va, 0x54u + i * 4u);
        if (o_va != 0u) {
            DS_VCALL(o_va, 0x04u, void (*)(ds_ptr), o_va);
            DS_FIELD_W(ds_ptr, arg0_va, 0x54u + i * 4u, 0u);
        }
        i++;
    } while (i < 4u);
    o_va = DS_FIELD_R(ds_ptr, arg0_va, 0x64u);
    if (o_va != 0u) {
        DS_VCALL(o_va, 0x04u, void (*)(ds_ptr), o_va);
    }
    DS_FIELD_W(ds_ptr, arg0_va, 0x64u, 0u);
    o_va = DS_FIELD_R(ds_ptr, arg0_va, 0x68u);
    if (o_va != 0u) {
        DS_VCALL(o_va, 0x04u, void (*)(ds_ptr), o_va);
    }
    DS_FIELD_W(ds_ptr, arg0_va, 0x68u, 0u);
    func_020536a8(arg0_va + 8u, 0);
    func_020535a8(arg0_va + 8u);
    func_02055c48(0);
}
