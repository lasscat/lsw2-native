/* Converted from lsw2-cpp (func_020baef0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020baef0 (196 bytes).
 * Names and types are inferred from the binary.
 */

/* Sound channel entry: index, state, channel and the volume/pan parameters. */
typedef struct Unk020baef0 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;} Unk020baef0;

void func_020baef0(ds_ptr p_va) {
    Unk020baef0 *p = (p_va != 0u) ? DS_PTR(Unk020baef0, p_va) : NULL;
    s32 vol;
    s32 pan;
    u8 *tbl  = DS_PTR(u8, (u32)DS_ADDR(data_0210dd98) + (u32)p->unk_00 * 0x1c);
    s32 mul  = tbl[7] * DS_FIELD_R(u8, DS_ADDR(data_0210db84), 0xC1);
    s32 diff = p->unk_03 - p->unk_05;

    vol = (diff * mul) >> 12;
    if (vol < 10) {
        if (vol > 0) {
            vol = 10;
        }
    }
    pan = (p->unk_04 * 127) >> 6;
    SND_WaitForFreeCommand(2);
    SND_SetChannelVolume(1 << p->unk_02, vol, 0);
    SND_SetChannelPan(1 << p->unk_02, pan);
    DS_FIELD_W(u8, DS_ADDR(data_0210dc34), (u32)p->unk_02, (tbl[8] & 0x10) ? 0xff : (vol + 0x60));
    p->unk_06 &= ~1;
}
