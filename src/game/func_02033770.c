/* Converted from lsw2-cpp (func_02033770) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02033770 (152 bytes).
 * Names and types are inferred from the binary.
 */
void func_02033770(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r2;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r2 = (u32)temp_r0 + 0x60;
    if (temp_r2 != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(s32, temp_r2, 0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, temp_r2, 4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, temp_r2, 8, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    }
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
    temp_r0_2                  = DS_FIELD_R(ds_ptr, arg0, 4);
    func_02004b68(temp_r0_2, 1, temp_r0_2, 2);
    func_0206763c((u32)DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  DS_FIELD_R(u8, arg0, 0x2E));
    func_020675d8((u32)DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  DS_FIELD_R(u8, arg0, 0x2D));
}
