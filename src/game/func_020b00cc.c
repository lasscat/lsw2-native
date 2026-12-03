/* Converted from lsw2-cpp (func_020b00cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b00cc(void) {
    u16 var_r7;
    u16 var_r8;
    s32 temp_r0;
    u16 mask;

    var_r8 = 0;
    for (var_r7 = 1; var_r7 < 0x10U; var_r7++) {
        if (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x12) & (1 << var_r7)) {
            if (func_020d89bc(var_r7, 3) == 0) {
                mask    = ~(1 << var_r7);
                temp_r0 = OS_DisableInterrupts();
                DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xA) &= mask;
                DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xC) &= mask;
                DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xE) &= mask;
                DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x10) &= mask;
                DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x12) &= mask;
                DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x14) &= mask;
                OS_RestoreInterrupts(temp_r0);
                MB_DisconnectChild(var_r7);
            } else {
                var_r8 |= 1 << var_r7;
            }
        }
    }
    if (var_r8 == 0) {
        func_020afcac(7);
    } else {
        func_020afcac(4);
    }
}
