/* Converted from lsw2-cpp (func_020bb26c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06 : 1;
    u8 f06b : 7;
    u8 f07;
    u8 pad08[8];
    u32 f10;
    u32 f14;
    u32 f18;
} SndCmd;

typedef struct {
    u8 f00[0x1C];
} SndSlot;

void func_020bb26c(void) {
    s32 i;
    ds_ptr cmd_va;
    SndCmd *cmd;

    i      = 0xB;
    cmd_va = DS_ADDR(data_0210dd7c);
    do {
        cmd = DS_PTR(SndCmd, cmd_va);
        switch (cmd->f01) {
            case 3:
                if ((SND_IsFinishedCommandTag(cmd->f18) == 1) && ((SND_GetChannelStatus() & (1u << cmd->f02)) == 0)) {
                    func_020bb488(cmd->f02, i | 0x20);
                    func_020ba9b0((ds_ptr)((u32)DS_ADDR(data_0210dd98) + (u32)cmd->f00 * 0x1Cu));
                    cmd->f01 = 0;
                } else if (cmd->f06) {
                    func_020baef0(cmd_va);
                }
                break;
            case 1:
                if (SND_IsFinishedCommandTag(cmd->f18) == 1) {
                    func_020ba9b0((ds_ptr)((u32)DS_ADDR(data_0210dd98) + (u32)cmd->f00 * 0x1Cu));
                    cmd->f01 = 0;
                }
                break;
            case 2:
                SND_WaitForCommandProc(cmd->f18);
                func_020ba9b0((ds_ptr)((u32)DS_ADDR(data_0210dd98) + (u32)cmd->f00 * 0x1Cu));
                cmd->f01 = 0;
                break;
            case 0:
                break;
            case 4:
                break;
        }
        cmd_va -= 0x1Cu;
        i -= 1;
    } while (i >= 0);
}
