/* Converted from lsw2-cpp (func_020b810c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b810c (476 bytes).
 *
 * Sound channel timer update.  arg0 selects one of the 16 channel records at
 * +0x4bc of the sound object (DS_GLOBAL(ds_ptr, data_0210daf0), 0x20 bytes each; byte +0xa is the
 * voice slot index, 0xff = none).  The function sums up to three signed offsets
 * (a per-record term scaled by 1/64, a term from the voice slot scaled by 1/128
 * or 1/256 and gated by the slot flag/type bytes, and a linearly interpolated
 * envelope term when record flag 0x20 is set), passes the sum with the record's
 * first word to func_020b8b1c, divides a constant by the result with the
 * hardware divider and programs the quotient as the channel timer.  Finally it
 * clears bit 0 of the record's 2 bit flag field at +0x11.
 */
typedef struct {
    u8 flag : 2;
    u8 rest : 6;} RecFlags;

enum {
    NO_VOICE_SLOT  = 0xff,
    TIMER_DIVIDEND = 0xffb0ff,
};

void func_020b810c(u8 arg0) {
    ds_ptr obj_va;
    u8 *rec;
    u8 *slot;
    u8 *obj;
    s32 handle;
    u8 idx;
    s32 sum;
    u8 flags;

    obj_va = DS_GLOBAL(ds_ptr, data_0210daf0);
    obj    = DS_PTR(u8, obj_va);
    sum    = 0;
    rec    = obj + 0x4bc + arg0 * 0x20;
    idx    = rec[0xa];
    if (idx == NO_VOICE_SLOT) {
        return;
    }
    slot   = obj + 0x3c + idx * 0x24;
    handle = *(s32 *) rec;

    if (rec[0xd] != 0) {
        u8 *e    = DS_PTR(u8, *(ds_ptr *) obj) + rec[9] * 0x24;
        s8 *tbl  = DS_PTR(s8, DS_FIELD_R(ds_ptr, DS_ADDR(data_02100998), (u32) e[0x23] * 4u));
        sum += (rec[0xd] * tbl[rec[0xe]]) >> 6;
    }

    flags = slot[0x22];
    if (((flags & 0x10) && (slot[3] == 8 || slot[3] == 0x15)) || ((flags & 0x20) && slot[2] >= 0xcb && slot[2] <= 0xd4)) {
        u32 sel  = ((RecFlags *) (slot + 0x21))->flag;
        s8 *tbl  = DS_PTR(s8, DS_FIELD_R(ds_ptr, DS_ADDR(data_02100998), sel * 4u));
        s32 sh   = (obj[0x2d] & 0x10) ? 7 : 8;
        sum += ((s16) slot[0x15] * (s16) tbl[rec[0xf]]) >> sh;
    }

    if (rec[0xb] & 0x20) {
        u8 *ent = DS_PTR(u8, *(ds_ptr *) (obj + 4)) + rec[5] * 32;
        u8 *q   = DS_PTR(u8, *(ds_ptr *) (ent + 0x1c));
        s32 i   = rec[0x1e];
        s8 *ys  = DS_PTR(s8, *(ds_ptr *) (q + 4));
        u16 *xs = DS_PTR(u16, *(ds_ptr *) q);
        s32 y0  = ys[i];
        s32 x0  = xs[i];
        s32 v   = _s32_div_f(((*(u16 *) (rec + 0x1c) - x0) * (ys[i + 1] - y0)) << 8, xs[i + 1] - x0) + (y0 << 8);
        sum += (v * 32) / 256;
    }

    handle = func_020b8b1c(handle, sum);
    DS_MMIO_W16(DS_REG_DIVCNT, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER, TIMER_DIVIDEND);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) handle);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, 0u);
    while (DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000) {
    }
    SND_SetChannelTimer(1 << arg0, DS_MMIO_R32(DS_REG_DIV_RESULT));
    ((RecFlags *) (rec + 0x11))->flag &= ~1;
}
