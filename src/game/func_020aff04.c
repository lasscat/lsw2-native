/* Converted from lsw2-cpp (func_020aff04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aff04(u16 aid) {
    if (func_020d89bc(aid, 2) == 0) {
        u16 mask  = (u16) ~(1 << aid);
        u32 state = OS_DisableInterrupts();
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xa) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xc) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xe) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x10) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x12) &= mask;
        DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x14) &= mask;
        OS_RestoreInterrupts(state);
        MB_DisconnectChild(aid);
    } else {
        u32 state                              = OS_DisableInterrupts();
        DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0xe, DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xe) & ~(1 << aid));
        DS_FIELD_W(u16, DS_ADDR(data_0210da80), 0x10, DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0x10) | (1 << aid));
        OS_RestoreInterrupts(state);
    }
}
