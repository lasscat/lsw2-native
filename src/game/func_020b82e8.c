/* Converted from lsw2-cpp (func_020b82e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b82e8 (820 bytes).
 *
 * Sound channel volume and pan update (sibling of func_020b810c, which sets
 * the timer).  arg0 selects one of the 16 channel records at +0x4bc of the
 * sound object (DS_PTR(Snd, DS_ADDR(data_0210daf0)), 0x20 bytes each); record byte +0xa is the
 * voice slot index (0xff = none, return).  If record flag 0x80 is set and the
 * slot type is 9, the channel is simply silenced.
 *
 * Otherwise the volume is the product of a global byte, two sound object
 * bytes, the entry/group/slot volume bytes and the record's 16-bit volume.
 * When record flag 0x08 is set it is scaled by a linearly interpolated
 * envelope point (the hardware divider computes the slope); flag 0x10 does
 * the same for the pan, which starts from the record pan byte plus the
 * entry's (byte +4 - centre) * scale / 8 and is clamped to 0..64.  The
 * volume is stored (halved for flag 0x02) in DS_PTR(u8, DS_ADDR(data_0210dc34))[arg0], split into
 * a volume and SND_SetChannelVolume shift (3..0), and both values are sent
 * to the channel.  Finally bit 1 of the 2-bit field at +0x11 is cleared.
 */
typedef struct {
    u8 flag : 2;
    u8 rest : 6;} RecFlags;

enum {
    NO_VOICE_SLOT  = 0xff,
    DIVCNT_BUSY    = 0x8000,
};

typedef struct {
    ds_ptr xs;
    ds_ptr ys;} Curve;

typedef struct {
    u8 pad0[6];
    s8 pan_scale;
    u8 pan_center;
    u8 volume;
    u8 pad9[0x14 - 9];
    ds_ptr vol_curve;
    ds_ptr pan_curve;
    u8 pad1c[4];} Ent;

typedef struct {
    u8 pad0[4];
    u8 pan_in;
    u8 ent;
    u8 vol_scale;
    u8 pan_base;
    u8 pad8;
    u8 grp;
    u8 slot;
    u8 flags;
    u8 padc[4];
    u8 flags2;
    RecFlags bits;
    u16 volume;
    u16 vol_x;
    u8 vol_i;
    u8 pad17;
    u16 pan_x;
    u8 pan_i;
    u8 pad1b[5];} Rec;

typedef struct {
    u8 pad0[3];
    u8 type;
    u8 pad4[2];
    u8 volume;
    u8 pad7[0x24 - 7];} Slot;

typedef struct {
    u8 pad0[4];
    u8 volume;
    u8 pad5[0x24 - 5];} Grp;

typedef struct {
    ds_ptr grps;
    ds_ptr ents;
    u8 pad8[0x2a - 8];
    u8 vol_a;
    u8 pad2b[0x36 - 0x2b];
    u8 vol_b;
    u8 pad37[0x3c - 0x37];
    Slot slots[32];
    Rec recs[16];} Snd;

/* ARM (0x0b4): W16 0x04000280=0; W32 0x04000290=num; then two W32 stores
 * at 0x04000298 (den low word) and 0x0400029c (den high word, zero). */
static inline void div_start(s32 num, s32 den) {
    DS_MMIO_W16(DS_REG_DIVCNT, 0);
    DS_MMIO_W32(DS_REG_DIV_NUMER, (u32) num);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) den);
    DS_MMIO_W32(0x0400029cu, 0);
}

/* ARM busy-wait polls DIVCNT with ldrh; the DS_MMIO read clears the busy bit
 * immediately so the loop exits.  Result is read with ldr at 0x040002a0. */
static inline s32 div_result(void) {
    while (DS_MMIO_R16(DS_REG_DIVCNT) & DIVCNT_BUSY) {
    }
    return (s32) DS_MMIO_R32(DS_REG_DIV_RESULT);
}

void func_020b82e8(u8 arg0) {
    Snd *obj;
    Rec *rec;
    Slot *slot;
    s32 pt;
    Curve *curve;
    u32 ent_idx;
    Ent *ents;
    u8 slot_idx;
    u8 flags;
    s32 vol;
    s32 pan;
    s32 shift;
    s32 chan_mask;

    curve    = 0;
    pt       = 0;
    obj      = DS_PTR(Snd, DS_ADDR(data_0210daf0));
    rec      = &obj->recs[arg0];
    slot_idx = rec->slot;
    slot     = &obj->slots[slot_idx];
    if (slot_idx == NO_VOICE_SLOT) {
        return;
    }

    if ((rec->flags2 & 0x80) && slot->type == 9) {
        SND_SetChannelVolume(1 << arg0, 0, 0);
        return;
    }

    if (rec->flags & 8) {
        u16 *xs;
        s8 *ys;
        s32 x0;
        curve = DS_PTR(Curve, DS_PTR(Ent, obj->ents)[rec->ent].vol_curve);
        pt    = rec->vol_i;
        xs    = DS_PTR(u16, curve->xs);
        ys    = DS_PTR(s8, curve->ys);
        x0    = xs[pt];
        div_start(((rec->vol_x - x0) * (ys[pt + 1] - ys[pt])) << 8, xs[pt + 1] - x0);
    }

    obj     = DS_PTR(Snd, DS_ADDR(data_0210daf0));
    ent_idx = rec->ent;
    ents    = DS_PTR(Ent, obj->ents);
    vol     = ((DS_PTR(u8, DS_ADDR(data_0210dc20))[0x24] * obj->vol_a) * ents[ent_idx].volume * DS_PTR(Grp, obj->grps)[rec->grp].volume) >> 19;
    vol     = (vol * (rec->volume * (obj->vol_b * slot->volume))) >> 23;
    flags   = rec->flags;
    if (flags & 8) {
        vol *= div_result() + (DS_PTR(s8, curve->ys)[pt] << 8);
        vol = (vol * rec->vol_scale) >> 4;
    } else {
        vol = vol * (rec->vol_scale << 10);
    }

    if (flags & 0x10) {
        u16 *xs;
        s8 *ys;
        s32 x0;
        curve = DS_PTR(Curve, ents[ent_idx].pan_curve);
        pt    = rec->pan_i;
        xs    = DS_PTR(u16, curve->xs);
        ys    = DS_PTR(s8, curve->ys);
        x0    = xs[pt];
        div_start((rec->pan_x - x0) * (ys[pt + 1] - ys[pt]), xs[pt + 1] - x0);
    }

    pan = rec->pan_base +
          (((rec->pan_in - ents[rec->ent].pan_center) * ents[rec->ent].pan_scale) >> 3);
    if (rec->flags & 0x10) {
        s32 env;
        env = div_result();
        env += DS_PTR(s8, curve->ys)[pt];
        if (rec->pan_base < 0x20) {
            env = env * rec->pan_base;
        } else {
            env = env * (0x40 - rec->pan_base);
        }
        pan += env >> 5;
    }
    if (pan < 0) {
        pan = 0;
    } else if (pan > 0x40) {
        pan = 0x40;
    }

    vol                 = (vol >> 13) - (vol >> 20);
    DS_PTR(u8, DS_ADDR(data_0210dc34))[arg0] = vol >> 4;
    if (rec->flags & 2) {
        DS_PTR(u8, DS_ADDR(data_0210dc34))[arg0] = DS_PTR(u8, DS_ADDR(data_0210dc34))[arg0] >> 1;
    }
    if (vol < 0x80) {
        shift = 3;
    } else if (vol < 0x200) {
        vol >>= 2;
        shift = 2;
    } else if (vol < 0x400) {
        vol >>= 3;
        shift = 1;
    } else {
        vol >>= 4;
        shift = 0;
    }
    chan_mask = 1 << arg0;
    SND_SetChannelVolume(chan_mask, vol, shift);
    SND_SetChannelPan(chan_mask, (pan << 1) - (pan >> 6));
    rec->bits.flag &= ~2;
}
