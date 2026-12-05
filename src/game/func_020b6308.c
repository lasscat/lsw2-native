/* Converted from lsw2-cpp (func_020b6308) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b6308 (516 bytes).
 *
 * Starts one sample of the 0x020bxxxx sound module.  DS_GLOBAL(s32, data_0210daf0) points at the
 * sound object:
 *   +0x00  pointer to an array of 0x24 byte voice records
 *   +0x04  pointer to an array of 0x20 byte descriptor records
 *   +0x3c  the voice records (indexed by the argument, stride 0x24)
 *   +0x4bc the channel records (indexed by voice[8], stride 0x20)
 * A voice record holds the sample id at [0], the descriptor index at [1], the
 * channel number at [8] and a flag byte at [0x22]; a channel record gets the
 * sample id at [4], the volume/format bytes at [5..9], the voice index at [0xa]
 * and the playback flags at [0x11].
 */

void func_020b6308(u32 idx) {
    ds_ptr sobj   = DS_GLOBAL(s32, data_0210daf0);
    u32    off    = idx * 0x24;
    ds_ptr vbase  = sobj + 0x3C;
    ds_ptr voice  = vbase + off;
    ds_ptr mid    = sobj + 0xBC;
    ds_ptr descs  = DS_FIELD_R(u32, sobj, 0x4);
    ds_ptr chbase = mid + 0x400;
    u8     sub    = DS_FIELD_R(u8, voice, 0x1);
    u8     sample = DS_FIELD_R(u8, vbase, off);
    ds_ptr desc   = descs + (u32)sub * 0x20;
    ds_ptr t10    = DS_FIELD_R(u32, desc, 0x10);
    ds_ptr rec    = DS_FIELD_R(u32, sobj, 0x0) + (u32)DS_FIELD_R(u8, t10, sample) * 0x24;
    ds_ptr chrec  = chbase + (u32)DS_FIELD_R(u8, voice, 0x8) * 0x20;
    ds_ptr tblc   = DS_FIELD_R(u32, desc, 0xC);
    ds_ptr tblpcm = DS_FIELD_R(u32, DS_ADDR(data_0210098c), 0x8);
    u8 dw;
    u32 v;
    u8 flg;
    u32 a2;
    u32 a5;
    s32 a3;
    u32 r6;
    u16 h;
    u32 x;

    DS_FIELD_W(u8, chrec, 0x4, sample);
    DS_FIELD_W(u8, chrec, 0x5, DS_FIELD_R(u8, voice, 0x1));
    DS_FIELD_W(u8, chrec, 0x6, DS_FIELD_R(u8, voice, 0x5));
    DS_FIELD_W(u8, chrec, 0x7, DS_FIELD_R(u8, voice, 0x7));
    DS_FIELD_W(u8, chrec, 0x8, DS_FIELD_R(u8, tblc, sample));
    DS_FIELD_W(u8, chrec, 0x9, DS_FIELD_R(u8, t10, sample));
    DS_FIELD_W(u8, chrec, 0xA, (u8)idx);

    dw = DS_FIELD_R(u8, descs, (u32)sub * 0x20);
    v  = (DS_FIELD_R(u8, chrec, 0x11) & ~0xC) | ((u32)(dw & 3) << 2);
    DS_FIELD_W(u8, chrec, 0x11, (u8)(((v & 0xFF) & ~3) | 3));

    v = (DS_FIELD_R(u32, rec, 0x14) >> 1) *
        (DS_PTR(u32, tblpcm)[DS_FIELD_R(u8, chrec, 0x8)] >> 5) >> 10;
    DS_FIELD_W(u32, chrec, 0, v);

    rec = DS_FIELD_R(u32, sobj, 0x0) + (u32)DS_FIELD_R(u8, chrec, 0x9) * 0x24;
    flg = DS_FIELD_R(u8, rec, 0x5);
    if (flg & 0x10) {
        a2 = DS_FIELD_R(u32, rec, 0xC);
        a5 = DS_FIELD_R(u32, rec, 0x10) - DS_FIELD_R(u32, rec, 0xC);
        a3 = 1;
    } else {
        a5 = DS_FIELD_R(u32, rec, 0x8);
        a2 = 0;
        a3 = 2;
    }

    if ((DS_FIELD_R(u8, voice, 0x22) & 8) && DS_FIELD_R(u8, voice, 0x3) == 0xF) {
        DS_FIELD_W(u8, voice, 0x12, DS_FIELD_R(u8, voice, 0x4));
        h = DS_FIELD_R(u16, voice, 0x12);
        flg = DS_FIELD_R(u8, rec, 0x5);
        x = h << 8;
        if (flg & 8) {
            r6 = 0;
        } else if (!(flg & 2)) {
            r6 = x >> 2;
        } else {
            r6 = x >> 1;
        }
        if (flg & 0x10) {
            if (r6 > a2) {
                r6 = a2;
            }
            a2 = a2 - r6;
        } else {
            if (r6 >= a5) {
                return;
            }
            a5 = a5 - r6;
        }
    } else {
        r6 = 0;
    }

    if (flg & 8) {
        x = 2;
    } else if (flg & 2) {
        x = 1;
    } else {
        x = 0;
    }

    SND_SetupChannelPcm((s32)DS_FIELD_R(u8, voice, 0x8), (s32)x,
                        DS_FIELD_R(u32, rec, 0x0) + r6 * 4, a3, a2, a5,
                        0, 0, 0xFFFF, 0x40);
    SND_StartTimer((s32)(1u << DS_FIELD_R(u8, voice, 0x8)), 0, 0, 0);
}
