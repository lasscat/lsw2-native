/* Converted from lsw2-cpp (func_02063324) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 game_save_validate_slots(void) {
    u32 var_r7;
    u32 var_r8;
    ds_ptr var_r9;
    ds_ptr var_r10;
    s32 temp_r1;

    var_r7  = 0;
    var_r9  = DS_ADDR(data_02104364);
    var_r8  = 0;
    var_r10 = var_r9;
    for (; var_r8 < 3U; var_r8++) {
        if (game_save_read_slot(var_r8) != 0) {
            if (func_020633dc(var_r8) != 0) {
                game_save_refresh_slot_record(var_r8);
                temp_r1 = DS_FIELD_R(s32, var_r9, 0x24);
                if ((temp_r1 != 0xFDDB597D) && (temp_r1 != 0x88CC44FF)) {
                    DS_FIELD_W(s8, var_r10, 0x48, 0);
                    DS_FIELD_W(s8, var_r10, 0x4B, 1);
                }
                if (DS_FIELD_R(s32, var_r9, 0x24) == 0xFDDB597D) {
                    DS_FIELD_W(s8, var_r10, 0x48, 0);
                }
            } else {
                game_save_reset_slot(var_r8);
                var_r7                         = 8;
                DS_FIELD_W(s8, var_r10, 0x4B, 1);
            }
        } else {
            return 1U;
        }
        var_r9 += 0xC;
        var_r10 += 1;
    }
    return var_r7;
}
