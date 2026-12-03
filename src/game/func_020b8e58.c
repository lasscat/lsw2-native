/* Converted from lsw2-cpp (func_020b8e58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b8e58(void) {
    u8 sp0[28];
    s32 temp_r5;

    if (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) & 0x80) {
        DS_FIELD_W(s8, DS_ADDR(data_0210db14), 0xB, 1);
        return;
    }
    temp_r5 = DS_GLOBAL(s32, data_0210daf0);
    CP_SaveContext(sp0);
    do {

    } while (SND_RecvCommandReply(0) != 0);
    func_020b3c1c();
    SND_FlushCommand(2);
    CPi_RestoreContext(sp0);
    DS_GLOBAL(s32, data_0210daf0) = temp_r5;
}
