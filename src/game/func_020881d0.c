/* Converted from lsw2-cpp (func_020881d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020881d0 (148 bytes).
 * Names and types are inferred from the binary.
 */
void func_020881d0(void) {
    s32 (*temp_r1)(void *, s32, s32);
    s32 temp_r2;
    s32 var_r2;
    u32 temp_lr;
    u32 var_r1;
    void *temp_r0;

    var_r1  = 0;
    temp_lr = DS_FIELD_R(u32, *((s32 *) (DS_ADDR(data_02109358) + (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 4))), 0x7FC);
    while (var_r1 < temp_lr) {
        temp_r0 =
            (void *) ((s32 *) ((u8 *) DS_FIELD_R(s32, ((s32 *) (DS_ADDR(data_0210930c) + (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 4))), 0x4C)) +
                      0x1BE)[var_r1 * 2];
        if (DS_FIELD_R(u16, temp_r0, 0xC) == 4) {
            if (DS_FIELD_R(u16, temp_r0, 0x212) == 0x40) {
                var_r2 = 1;
            } else {
                var_r2 = 0;
            }
            temp_r2 = var_r2 | 0x46;
            if (temp_r2 != 0) {
                temp_r1 = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, temp_r0, 0), 0x40);
                temp_r1(temp_r0, temp_r1, temp_r2);
                return;
            }
        }
        var_r1 += 1;
    }
}
