/* Converted from lsw2-cpp (func_020881d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020881d0 (148 bytes).
 * Names and types are inferred from the binary.
 */
void func_020881d0(void) {
    s32 temp_r2;
    s32 var_r2;
    u32 temp_lr;
    u32 var_r1;
    ds_ptr fn_va;
    ds_ptr r0_va;
    ds_ptr r4_va;
    ds_ptr temp_r0;
    u32 idx;

    idx     = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
    var_r1  = 0;
    r0_va   = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);
    temp_lr = DS_FIELD_R(u32, r0_va, 0x7FC);
    while (var_r1 < temp_lr) {
        r4_va   = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32)idx * 4u, 0x4C);
        temp_r0 = DS_FIELD_R(ds_ptr, r4_va + var_r1 * 8u, 0x6F8);
        if (DS_FIELD_R(u16, temp_r0, 0xC) == 4) {
            if (DS_FIELD_R(u16, temp_r0, 0x212) == 0x40) {
                var_r2 = 1;
            } else {
                var_r2 = 0;
            }
            temp_r2 = var_r2 | 0x46;
            if (temp_r2 != 0) {
                fn_va = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, temp_r0, 0), 0x40);
                DS_VCALL(temp_r0, 0x40u, s32 (*)(ds_ptr, ds_ptr, s32),
                         temp_r0, fn_va, temp_r2);
                return;
            }
        }
        var_r1 += 1;
    }
}
