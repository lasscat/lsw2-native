/* Converted from lsw2-cpp (func_020bb84c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04[0x14];
    s32 f18;} SndCmd;

typedef struct {
    u8 f00[8];
    u8 f08;
    u8 f09[0x13];} SndSlot;

void func_020bb84c(void) {
    s32 i;
    SndSlot *slot;
    SndCmd *cmd;
    s32 arg;

    cmd = DS_PTR(SndCmd, DS_ADDR(data_0210dd7c));
    for (i = 11; i >= 0; i--) {
        if (cmd->f01 == 4) {
            slot = &DS_PTR(SndSlot, DS_ADDR(data_0210dd98))[cmd->f00];
            if (slot->f08 & 0x10) {
                arg = 0xFF;
            } else {
                arg = cmd->f03 + 0xBE;
            }
            cmd->f01 = 3;
            cmd->f02 = func_020bb388(i | 0x20, arg);
            if (cmd->f02 != 0xFF) {
                func_020bb3f8(cmd->f02, i | 0x20);
                SND_WaitForFreeCommand(4);
                func_020bada8(cmd->f02, ds_host_to_va(slot));
                func_020baef0(ds_host_to_va(cmd));
                SND_StartTimer(1 << cmd->f02, 0, 0, 0);
                cmd->f18 = SND_GetCurrentCommandTag();
            } else {
                cmd->f01 = 1;
            }
        }
        cmd--;
    }
}
