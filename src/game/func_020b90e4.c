/* Converted from lsw2-cpp (func_020b90e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

#define STATE DS_ADDR(data_0210db14)

void func_020b90e4(u32 arg0, u8 arg1) {
    u32 var_r5;
    u8 var_r4;
    u8 temp_r0;
    u8 temp_r2;
    u16 temp_r1;

    var_r5 = arg0;
    var_r4 = arg1;
    if (DS_FIELD_R(u8, STATE, 0xA) & 0x20) {
        return;
    }
    if (var_r5 >= 0x1DU) {
        var_r5 = 0;
    }
    if ((var_r5 == DS_FIELD_R(u8, STATE, 9)) && !(DS_FIELD_R(u8, STATE, 0xA) & 2)) {
        return;
    }
    func_020b94e4();
    temp_r1 = DS_FIELD_R(u16, DS_ADDR(data_02100a00), var_r5 * 4u);
    temp_r2 = DS_FIELD_R(u8, DS_ADDR(data_02100a02), var_r5 * 4u);
    temp_r0 = DS_FIELD_R(u8, DS_ADDR(data_02100a03), var_r5 * 4u);
    if (var_r4 == 0xFF) {
        var_r4 = temp_r0;
    }
    game_audio_start_sequence(0, temp_r1, temp_r2, var_r4);
    DS_FIELD_W(u8, STATE, 0xA, (u8)(DS_FIELD_R(u8, STATE, 0xA) & ~2));
    if (!(DS_FIELD_R(u8, STATE, 0xA) & 1)) {
        DS_FIELD_W(u8, STATE, 9, (u8)var_r5);
    }
    func_020b94fc();
}
