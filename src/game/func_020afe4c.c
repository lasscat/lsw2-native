/* Converted from lsw2-cpp (func_020afe4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef u32 OSIntrMode;

void func_020afe4c(s32 arg0) {
    u16 mask;
    OSIntrMode state;
    if (func_020d89bc(arg0, 0) == 0) {
        mask  = (u16) ~(1 << arg0);
        state = OS_DisableInterrupts();
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xA) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xC) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xE) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x10) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x12) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x14) &= mask;
        OS_RestoreInterrupts(state);
        MB_DisconnectChild(arg0);
    } else {
        state                                 = OS_DisableInterrupts();
        DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0xC, DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xC) & ~(1 << arg0));
        DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0xA, DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xA) & ~(1 << arg0));
        OS_RestoreInterrupts(state);
    }
}
