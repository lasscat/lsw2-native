/* Converted from lsw2-cpp (func_0200ad80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200ad80(ds_ptr arg0, ds_ptr arg1_va) {
    s64 t;
    s32 sqrt;
    s64 div;

    DS_FIELD_W(s32, arg0, 0, DS_FIELD_R(s32, arg1_va, 0));
    DS_FIELD_W(s32, arg0, 4, DS_FIELD_R(s32, arg1_va, 4));
    DS_FIELD_W(s32, arg0, 8, DS_FIELD_R(s32, arg1_va, 8));

    if ((DS_FIELD_R(s32, arg0, 0) == 0) && (DS_FIELD_R(s32, arg0, 4) == 0) && (DS_FIELD_R(s32, arg0, 8) == 0)) {
        if (arg0 == DS_ADDR(data_020ff9b4)) {
            return;
        }
        DS_FIELD_W(s32, arg0, 0, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, arg0, 4, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, arg0, 8, DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
        return;
    }

    t = (s64) DS_FIELD_R(s32, arg0, 0) * DS_FIELD_R(s32, arg0, 0);
    t += (s64) DS_FIELD_R(s32, arg0, 4) * DS_FIELD_R(s32, arg0, 4);
    t += (s64) DS_FIELD_R(s32, arg0, 8) * DS_FIELD_R(s32, arg0, 8);

    DS_MMIO_W16(0x04000280u, 2);
    DS_MMIO_W64(0x04000290u, 1LL << 56);
    DS_MMIO_W64(0x04000298u, t);

    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);

    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    sqrt = (s32) DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000) {
    }
    div = (s64) DS_MMIO_R64(0x040002A0u);

    div *= sqrt;

    DS_FIELD_W(s32, arg0, 0, (s32) ((div * DS_FIELD_R(s32, arg0, 0) + (1LL << 44)) >> 45));
    DS_FIELD_W(s32, arg0, 4, (s32) ((div * DS_FIELD_R(s32, arg0, 4) + (1LL << 44)) >> 45));
    DS_FIELD_W(s32, arg0, 8, (s32) ((div * DS_FIELD_R(s32, arg0, 8) + (1LL << 44)) >> 45));
}
