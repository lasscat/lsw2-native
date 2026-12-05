/* Converted from lsw2-cpp (func_020469d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020469d0 (340 bytes).
 * Names and types are inferred from the binary. */

typedef s32 (*Callback)(ds_ptr, s32);

void func_020469d0(ds_ptr arg0) {
    ds_ptr cb_va;
    u8 temp_r2;
    u8 temp_r2_2;
    u8 temp_r3;
    ds_ptr temp_r1;

    if (DS_FIELD_R(u8, arg0, 0x1C) == 0) {
        return;
    }
    if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x5D2) & 2) {
        func_02046d00(arg0, DS_FIELD_R(u8, DS_ADDR(data_020ed2f3), (u32) DS_FIELD_R(u8, arg0, 0x16) * 0x10u));
    }
    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 4);
    if ((DS_FIELD_R(u16, temp_r1, 0x5D2) & 0x800) && !(DS_FIELD_R(u8, temp_r1, 0x6C4) & 3) &&
        ((temp_r2 = DS_FIELD_R(u8, arg0, 0x16), temp_r3 = DS_FIELD_R(u8, DS_ADDR(data_020ed2f1), (u32) temp_r2 * 0x10u),
          (temp_r3 == 0)) ||
         (((u32) DS_FIELD_R(u16, temp_r1, 0x186) << 0x1D) >> 0x1F) != 0)) {
        if (temp_r3 != 0) {
            DS_FIELD_W(u8, arg0, 0x1A, 1U);
        } else {
            func_02046d00(arg0, DS_FIELD_R(u8, DS_ADDR(data_020ed2f4), (u32) temp_r2 * 0x10u));
        }
    }
    if ((((u32) DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x14E) << 0x1E) >> 0x1F) == 1) {
        temp_r2_2 = DS_FIELD_R(u8, arg0, 0x16);
        if (DS_FIELD_R(u8, DS_ADDR(data_020ed2f2), (u32) temp_r2_2 * 0x10u) == 0) {
            func_02046d00(arg0, DS_FIELD_R(u8, DS_ADDR(data_020ed2f5), (u32) temp_r2_2 * 0x10u));
        }
    }
    if ((DS_FIELD_R(u8, arg0, 0x1A) != 0) &&
        (((u32) DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x186) << 0x1C) >> 0x1F) != 0) {
        func_02046d00(arg0, DS_FIELD_R(u8, DS_ADDR(data_020ed2f4), (u32) DS_FIELD_R(u8, arg0, 0x16) * 0x10u));
    }
    cb_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ed2ec), (u32) DS_FIELD_R(u8, arg0, 0x16) * 0x10u);
    if (cb_va == 0u) {
        return;
    }
    DS_ICALL(cb_va, Callback, arg0, 0);
}
