/* Converted from lsw2-cpp (func_02068598) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02068598 (488 bytes).
 * Names and types are inferred from the binary.
 */
void func_02068598(ds_ptr arg0) {
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r1;
    s32 var_r1_2;

    temp_r0 = func_0205eacc(arg0 + 0xC, 0xA, 0x20, 0x20);
    if (temp_r0 != -1) {
        if (temp_r0 >= 2) {
            func_020687b4(arg0, temp_r0 - 2);
            DS_FIELD_W(s8, arg0, 0x36, (s8) (temp_r0 - 2));
        } else {
            temp_r1 = DS_FIELD_R(s32, arg0, 0x20);
            if (temp_r0 == 0) {
                var_r1 = temp_r1 - 1;
                {
                    s32 n;
                    n = DS_FIELD_R(s32, arg0, 0x28);
                    if (var_r1 < (s32) DS_FIELD_R(s32, arg0, 0x24)) {
                        var_r1 = n - 1;
                    }
                }
                DS_FIELD_W(s32, arg0, 0x20, var_r1);
            } else {
                temp_r1_2 = temp_r1 + 1;
                var_r0    = DS_FIELD_R(s32, arg0, 0x24);
                if (temp_r1_2 != DS_FIELD_R(s32, arg0, 0x28)) {
                    var_r0 = temp_r1_2;
                }
                DS_FIELD_W(s32, arg0, 0x20, var_r0);
            }
            game_audio_play_sfx(0xB6, 0);
            DS_FIELD_W(s8, DS_ADDR(data_02104d90), 0x51, (s8) DS_FIELD_R(s32, arg0, 0x20));
            func_02068d74(arg0);
        }
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x200, 4) != 0) {
        var_r1_2 = DS_FIELD_R(s32, arg0, 0x20) - 1;
        {
            s32 n;
            n = DS_FIELD_R(s32, arg0, 0x28);
            if (var_r1_2 < (s32) DS_FIELD_R(s32, arg0, 0x24)) {
                var_r1_2 = n - 1;
            }
        }
        DS_FIELD_W(s32, arg0, 0x20, var_r1_2);
        game_audio_play_sfx(0xB6, 0);
        DS_FIELD_W(s8, DS_ADDR(data_02104d90), 0x51, (s8) DS_FIELD_R(s32, arg0, 0x20));
        func_02068d74(arg0);
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x100, 4) != 0) {
        temp_r1_3 = DS_FIELD_R(s32, arg0, 0x20) + 1;
        var_r0_2  = DS_FIELD_R(s32, arg0, 0x24);
        if (temp_r1_3 != DS_FIELD_R(s32, arg0, 0x28)) {
            var_r0_2 = temp_r1_3;
        }
        DS_FIELD_W(s32, arg0, 0x20, var_r0_2);
        game_audio_play_sfx(0xB6, 0);
        DS_FIELD_W(s8, DS_ADDR(data_02104d90), 0x51, (s8) DS_FIELD_R(s32, arg0, 0x20));
        func_02068d74(arg0);
    }
    if ((func_02068780(arg0) == 0) && (DS_FIELD_R(u8, arg0, 0x35) == 0)) {
        if ((game_input_is_any_just_pressed(DS_ADDR(data_021027f8), 2) != 0) && (DS_FIELD_R(s32, DS_ADDR(data_02104d90), 0) & 1)) {
            game_state_queue_slot_message(DS_ADDR(data_02102900), 1, 0xB, 0);
            func_02087044(DS_ADDR(data_02104d90));
            return;
        }
        goto block_26;
    }
block_26:
    if (DS_FIELD_R(u8, arg0, 0x35) == 0) {
        return;
    }
    if (func_020691b4(arg0, 0) == 0) {
        return;
    }
    func_02068d74(arg0);
}
