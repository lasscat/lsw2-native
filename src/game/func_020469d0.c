/* Converted from lsw2-cpp (func_020469d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020469d0 (340 bytes).
 * Names and types are inferred from the binary.
 */
void func_020469d0(ds_ptr arg0) {
    s32 (*temp_r2_3)(void *, s32);
    u8 temp_r2;
    u8 temp_r2_2;
    u8 temp_r3;
    void *temp_r1;

    if (DS_FIELD_R(u8, arg0, 0x1C) == 0) {
        return;
    }
    if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x5D2) & 2) {
        func_02046d00(arg0, *((u8 *) (DS_ADDR(data_020ed2f3) + (DS_FIELD_R(u8, arg0, 0x16) * 0x10))));
    }
    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 4);
    if ((DS_FIELD_R(u16, temp_r1, 0x5D2) & 0x800) && !(DS_FIELD_R(u8, temp_r1, 0x6C4) & 3) &&
        ((temp_r2 = DS_FIELD_R(u8, arg0, 0x16), temp_r3 = *((u8 *) (DS_ADDR(data_020ed2f1) + (temp_r2 * 0x10))),
          (temp_r3 == 0)) ||
         (((u32) (DS_FIELD_R(u16, temp_r1, 0x186) << 0x1D) >> 0x1F) != 0))) {
        if (temp_r3 != 0) {
            DS_FIELD_W(u8, arg0, 0x1A, 1U);
        } else {
            func_02046d00(arg0, *((u8 *) (DS_ADDR(data_020ed2f4) + (temp_r2 * 0x10))));
        }
    }
    if (((u32) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x14E) << 0x1E) >> 0x1F) == 1) {
        temp_r2_2 = DS_FIELD_R(u8, arg0, 0x16);
        if (*((u8 *) (DS_ADDR(data_020ed2f2) + (temp_r2_2 * 0x10))) == 0) {
            func_02046d00(arg0, *((u8 *) (DS_ADDR(data_020ed2f5) + (temp_r2_2 * 0x10))));
        }
    }
    if ((DS_FIELD_R(u8, arg0, 0x1A) != 0) &&
        (((u32) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x186) << 0x1C) >> 0x1F) != 0)) {
        func_02046d00(arg0, *((u8 *) (DS_ADDR(data_020ed2f4) + (DS_FIELD_R(u8, arg0, 0x16) * 0x10))));
    }
    temp_r2_3 = *(s32(**)(void *, s32))(DS_ADDR(data_020ed2ec) + (DS_FIELD_R(u8, arg0, 0x16) * 0x10));
    if (temp_r2_3 == NULL) {
        return;
    }
    temp_r2_3(arg0, 0);
}
