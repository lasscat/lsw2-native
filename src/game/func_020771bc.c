/* Converted from lsw2-cpp (func_020771bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020771bc (600 bytes). */

typedef struct {
    u32 f_0;
    u8 pad[0x10];} Rec;

void func_020771bc(ds_ptr arg0, s32 arg1) {
    s8 var_r5;
    s32 var_r4;
    u32 var_r6;
    u32 temp_r1;
    s32 temp_idx;
    s32 var_off;

    var_r5 = func_02077174(arg0);
    if (DS_FIELD_R(u8, arg0, 0xD0) == 1) {
        if (func_02086588(DS_ADDR(data_02104d90), var_r5) == 0) {
            func_02077d04(arg0, 0);
        } else {
            func_02077d04(arg0, DS_FIELD_PTR(Rec, DS_ADDR(data_020eedb0), (u32)var_r5 * 0x14u)->f_0);
        }
        if (func_02086588(DS_ADDR(data_02104d90), var_r5) != 0 || game_save_is_character_unlocked(DS_ADDR(data_02104d90), var_r5) != 0) {
            func_02077e60(arg0, var_r5 + 0x1CB);
        } else {
            func_02077e60(arg0, 0x29A);
        }
        if (DS_FIELD_R(s8, arg0, 0xD2) != (arg1 & 0xFF)) {
            return;
        }
        if (func_02086588(DS_ADDR(data_02104d90), var_r5) != 0) {
            if (func_02078030(arg0, DS_FIELD_PTR(Rec, DS_ADDR(data_020eedb0), (u32)var_r5 * 0x14u)->f_0) == 0) {
                return;
            }
            game_save_unlock_character(DS_ADDR(data_02104d90), var_r5);
            func_02077d04(arg0, 0);
            func_02077414(arg0);
            game_save_try_store_active_slot(DS_ADDR(data_02104d90), 0);
            temp_idx = arg1 + 13;
            temp_r1  = DS_FIELD_R(u32, arg0, (u32)temp_idx * 4u + 0xDCu);
            DS_FIELD_R(u32, temp_r1, 0x14) &= ~0xF000;
        } else {
            game_audio_play_sfx(0xB7, 0);
        }
    } else {
        if (DS_FIELD_R(u8, arg0, 0xD0) != 0 && DS_FIELD_R(u8, arg0, 0xD0) != 2) {
            return;
        }
        var_r4  = DS_FIELD_R(s32, DS_ADDR(data_020ee388), (u32)var_r5 * 4u);
        var_off = 0;
        if (DS_FIELD_R(u8, arg0, 0xD0) == 0) {
            var_r4  = DS_FIELD_R(s32, DS_ADDR(data_020ee2f4), (u32)var_r5 * 4u);
            var_off = 0x16;
        }
        var_r6 = var_r5 + var_off;
        if (func_0208671c(DS_ADDR(data_02104d90), var_r6) != 0) {
            func_02077d04(arg0, 0);
        } else {
            func_02077d04(arg0, var_r4);
        }
        if (DS_FIELD_R(u8, arg0, 0xD0) == 0 && func_0208671c(DS_ADDR(data_02104d90), var_r6) != 0) {
            func_02077f04(arg0, var_r5 + 0x261);
        } else {
            func_02077e60(arg0, var_r6 + 0x243);
        }
        if (DS_FIELD_R(s8, arg0, 0xD2) != (arg1 & 0xFF)) {
            return;
        }
        if (func_0208671c(DS_ADDR(data_02104d90), var_r6) != 0) {
            return;
        }
        if (func_02078030(arg0, var_r4) == 0) {
            return;
        }
        game_save_unlock_extra(DS_ADDR(data_02104d90), var_r6);
        func_02077d04(arg0, 0);
        func_02077414(arg0);
        game_save_try_store_active_slot(DS_ADDR(data_02104d90), 0);
    }
}
