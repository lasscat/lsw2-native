/* Converted from lsw2-cpp (func_0207a76c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207a76c(ds_ptr arg0_va) {
    u32 i;
    ds_ptr o;

    i = 0u;
    do {
        o = DS_FIELD_R(ds_ptr, arg0_va, 0xDCu + i * 4u);
        if (o != 0u) {
            DS_VCALL(o, 0x4u, void (*)(ds_ptr), o);
            DS_FIELD_W(ds_ptr, arg0_va, 0xDCu + i * 4u, 0u);
        }
        i++;
    } while (i < 0x14u);
    o = DS_FIELD_R(ds_ptr, arg0_va, 0x12Cu);
    if (o == 0u) {
        return;
    }
    DS_VCALL(o, 0x4u, void (*)(ds_ptr), o);
    DS_FIELD_W(ds_ptr, arg0_va, 0x12Cu, 0u);
}
