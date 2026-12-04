/* Converted from lsw2-cpp (func_020bb4fc) for lsw2-native (32-bit NDS Virtual Arena). */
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
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
} SndCmd;

typedef struct {
    ds_ptr ptr;
    u16 id;
    s8 refs;
    u8 f07;
    u8 flags;
    u8 f09;
    u8 f0a;
    u8 pad0b;
    s32 count;
    s32 f10;
    s32 f14;
    s32 f18;
} SndSlot;

typedef struct {
    u8 pad00[0x14];
    u8 chanPrio[0x14];
    SndCmd cmds[12];
    u8 pad178[0x178 - 0x28 - 12 * 0x1C];
    SndSlot slots[1];
} SndMgr;

enum {
    SND_ID_NONE      = 0xFFFF, /* id meaning "no sound": nothing is started */
    SND_NONE         = 0xFF,   /* no free command / slot / channel */
    SND_CMD_LAST     = 11,     /* the 12 commands are scanned from 11 down to 0 */
    CMD_STATE_FREE   = 0,
    CMD_STATE_ACTIVE = 3,      /* polled by func_020bb26c until its tag finishes */
    SND_OWNER_CMD    = 0x20,   /* channel owner class for commands (| index) */
    SLOT_FLAG_10     = 0x10,   /* slot flag: channel requested at priority 0xFF */
    SND_PRIO_BIAS    = 0xBE,   /* added to cmd->f03 to form the channel priority */
    SND_SERIAL_SHIFT = 8       /* handle = index | serial << 8 */
};

/*
 * Starts sound `id` on a free command entry. Loads the sound into a slot
 * (func_020ba9f0), fills the command (f03/f04/f08 default to the slot's
 * f09/f0a/f18 when passed as 0xFF/0xFF/0), stamps it with the next serial
 * from DS_GLOBAL(s32, data_0210db84), then allocates a channel with priority prio
 * (func_020bb388), claims it and starts its timer. Returns the handle
 * index | serial << 8, or -1 if no command, slot or channel is available
 * (on channel failure the slot is released and the command freed again).
 */
s32 func_020bb4fc(u16 id, u16 flags, s32 a2, s32 a3, ds_vec3 arg, s32 a5) {
    s32 param = (s32) flags;
    s32 idx;
    SndCmd *cmd;
    ds_ptr snd_va;
    SndSlot *snd;
    s32 i;
    s32 prio;

    if (id == SND_ID_NONE) {
        return -1;
    }
    idx = SND_NONE;
    for (i = SND_CMD_LAST; i >= 0; i--) {
        if (DS_GLOBAL(SndMgr, data_0210dc20).cmds[i].f01 == CMD_STATE_FREE) {
            idx = i;
            break;
        }
    }
    if (idx == SND_NONE) {
        return -1;
    }
    cmd      = &DS_GLOBAL(SndMgr, data_0210dc20).cmds[idx];
    cmd->f00 = (u8) func_020ba9f0(id, arg);
    if (cmd->f00 == SND_NONE) {
        return -1;
    }
    snd_va   = DS_ADDR(data_0210dc20) + 0x178u + (u32) cmd->f00 * 0x1Cu;
    snd      = DS_PTR(SndSlot, snd_va);
    cmd->f01 = CMD_STATE_ACTIVE;
    cmd->f14 = a5;
    cmd->f10 = DS_GLOBAL(s32, data_0210db84)++;
    if (a2 == SND_NONE) {
        a2 = snd->f09;
    }
    cmd->f03 = (u8) a2;
    if (a3 == SND_NONE) {
        a3 = snd->f0a;
    }
    cmd->f04 = (u8) a3;
    if (param == 0) {
        param = snd->f18;
    }
    cmd->f08 = param;
    cmd->f0c = param;
    cmd->f05 = 0;
    cmd->f06 = 1;
    cmd->f18 = 0;
    if (snd->flags & SLOT_FLAG_10) {
        prio = SND_NONE;
    } else {
        prio = cmd->f03 + SND_PRIO_BIAS;
    }
    cmd->f02 = (u8) func_020bb388(idx | SND_OWNER_CMD, prio);
    if (cmd->f02 != SND_NONE) {
        func_020bb3f8(cmd->f02, (u8) (idx | SND_OWNER_CMD));
        DS_GLOBAL(SndMgr, data_0210dc20).chanPrio[cmd->f02] = (u8) prio;
        func_020bada8(cmd->f02, snd_va);
        SND_StartTimer((s32) (1u << cmd->f02), 0, 0, 0);
        cmd->f18 = SND_GetCurrentCommandTag();
        return (s32) ((u32) idx | ((u32) cmd->f10 << SND_SERIAL_SHIFT));
    }
    func_020ba9b0(snd_va);
    cmd->f01 = CMD_STATE_FREE;
    return -1;
}
