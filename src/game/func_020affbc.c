/* Converted from lsw2-cpp (func_020affbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020affbc(void) {
    s32 m2c_irq;
    u16 temp_r0;
    u16 var_r5;

    func_020afcac(3);
    var_r5 = 1;
    do {
        if ((DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xA) & (1 << var_r5)) && (func_020b01e0(var_r5) == 1)) {
            temp_r0                                = ~(1 << var_r5);
            m2c_irq                                = OS_DisableInterrupts();
            DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0xA, (u16) (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xA) & temp_r0));
            DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0xC, (u16) (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xC) & temp_r0));
            DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0xE, (u16) (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xE) & temp_r0));
            DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0x10, (u16) (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x10) & temp_r0));
            DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0x12, (u16) (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x12) & temp_r0));
            DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0x14, (u16) (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x14) & temp_r0));
            OS_RestoreInterrupts(m2c_irq);
            MB_DisconnectChild(var_r5);
        }
        var_r5 += 1;
    } while ((u32) var_r5 < 0x10U);
}
