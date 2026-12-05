/* Converted from lsw2-cpp (func_0200f274) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * ARM evidence (frozen ELF32 .o disassembly, func_0200f274+0x00..0x284):
 *   sub sp,sp,#0x3c; sl=r0 (self)
 *   r9=[sl,#0x68], r6=[sl,#0x64], r4=[sl,#0x60]
 *   scale(v) = (((s64)v<<16)+0x800)>>12  (asr sign / adds 0x800 / lsr#12 / orr sign<<20)
 *     -> [sp]=dx (from 0x60), [sp,#4]=dy (0x64), [sp,#8]=dz (0x68)
 *   r8=[sl,#0x20] (shape); shape[4]+=dx, shape[8]+=dy, shape[0xc]+=dz
 *   zero six words at sp+0x24 (box), then BLX [ [shape] + 0x4 ] with (shape, &box)
 *   stamp: r3=data_021019d8; r2=[r3]; [r3]=r2+1
 *   func_020555c4(&it, data_021094ac, &box)
 *   while (func_02055684(&it)==0):
 *     for (n=func_02055660(&it); n; n=[n,#4]):
 *       o=[n,#0]; ld [o,#0xc]&6; ld [o,#8]&0x00200802; cmp o,self; ld [o,#0x28] vs stamp
 *       group=[o,#0x84]; mask=[data_027e007c + (self->0x84)*4]; if !(mask&(1<<group)) && group!=1 skip
 *       [o,#0x28]=stamp; oshape=[o,#0x20]; if oshape && [oshape,#0x26] && func_01ff84bc(shape,oshape):
 *         kind=[o,#0xc]&0xffff;
 *         if kind&2: type=[o,#0x6bb]; if type<0x54 || type>0x63: report(o)
 *         else if kind&4: report(o)
 *     func_02055630(&it)
 *   restore shape[4]-=dx, [8]-=dy, [0xc]-=dz
 *
 * report(o) (0x1c4/0x1fc, two identical sites):
 *   BLX [ [self] + 0x44 ] (self, ret=s32 in r0); r2=r0; r0=o; r1=self
 *   BLX [ [o] + 0x2c ] (o, self, r2, 0xb)
 *   The slot-0x44 call MUST precede the slot-0x2c call, so its result is
 *   captured in a local before the second dispatch.
 *
 * Literal pool: data_021019d8 @0x284, data_021094ac @0x288, data_027e007c @0x28c,
 *   0x00200802 @0x290 (EXCLUDE_FLAGS). All rtype2 verified.
 * Load widths: byte (0x6bb, 0x26), half (0xc), word (vectors, stamp, mask, list links, shape).
 */
enum {
    KIND_MASK        = 0x6,
    KIND_BIT1        = 0x2,
    KIND_BIT2        = 0x4,
    EXCLUDE_FLAGS    = 0x200802,
    SPECIAL_GROUP    = 1,
    SKIPPED_TYPE_MIN = 0x54,
    SKIPPED_TYPE_MAX = 0x63,
    OVERLAP_CODE     = 0xb,
};

/* Rounded Q16 -> Q12 position scale from the asr/adds/lsr/orr sequence. */
static inline s32 scale(s32 v)
{
    return (s32)((((s64)v << 16) + 0x800) >> 12);
}

/* Sweep test: moves this object's shape by the scaled +0x60/+0x64/+0x68 offset,
 * collects every object in the grid cells under the moved shape's bounds, and
 * reports each eligible overlapping object.  Each object is visited once per
 * call (query stamp).  The shape is moved back afterwards.  Both DS stack
 * buffers are restored before the single return. */
void func_0200f274(ds_ptr self)
{
    s32 dz = scale(DS_FIELD_R(s32, self, 0x68));
    s32 dy = scale(DS_FIELD_R(s32, self, 0x64));
    s32 dx = scale(DS_FIELD_R(s32, self, 0x60));
    ds_ptr mark = ds_stack_mark();
    ds_ptr box = ds_stack_alloc(24u);
    ds_ptr it = ds_stack_alloc(24u);
    ds_ptr shape = DS_FIELD_R(ds_ptr, self, 0x20);
    ds_ptr n;
    s32 i;

    /* Temporarily move the shape to the probed position. */
    DS_FIELD_W(s32, shape, 0x4, DS_FIELD_R(s32, shape, 0x4) + dx);
    DS_FIELD_W(s32, shape, 0x8, DS_FIELD_R(s32, shape, 0x8) + dy);
    DS_FIELD_W(s32, shape, 0xc, DS_FIELD_R(s32, shape, 0xc) + dz);

    /* Six zero words at sp+0x24. */
    for (i = 0; i < 6; ++i) {
        DS_FIELD_W(s32, box, (u32)i * 4u, 0);
    }
    /* BLX [ [shape] + 0x4 ] (shape, box). */
    DS_VCALL(shape, 0x4u, void (*)(ds_ptr, ds_ptr), shape, box);

    DS_GLOBAL(s32, data_021019d8)++; /* new query stamp */
    func_020555c4(it, (s32)DS_ADDR(data_021094ac), box);
    while (!func_02055684(it)) {
        for (n = (ds_ptr)func_02055660(it); n != 0u;
             n = DS_FIELD_R(ds_ptr, n, 0x4)) {
            ds_ptr o = DS_FIELD_R(ds_ptr, n, 0x0);
            ds_ptr oshape;
            s32 group;
            u32 kind;
            u32 type;
            if ((DS_FIELD_R(u16, o, 0xc) & KIND_MASK) &&
                !(DS_FIELD_R(u32, o, 0x8) & EXCLUDE_FLAGS) && o != self &&
                DS_FIELD_R(s32, o, 0x28) != DS_GLOBAL(s32, data_021019d8)) {
                /* Group filter: self's group (+0x84) mask must contain o's group. */
                group = DS_FIELD_R(s32, o, 0x84);
                {
                    u32 gbit = ((u32)group < 32u) ? (1u << (u32)group) : 0u;
                    if (!(DS_FIELD_R(u32, DS_ADDR(data_027e007c),
                                     (u32)DS_FIELD_R(s32, self, 0x84) * 4u) &
                          gbit) && group != SPECIAL_GROUP) {
                        continue;
                    }
                }
                /* r2 = [data_021019d8] = stamp; str r2,[o,#0x28]. */
                {
                    s32 stamp = DS_GLOBAL(s32, data_021019d8);
                    DS_FIELD_W(s32, o, 0x28, stamp);
                }
                oshape = DS_FIELD_R(ds_ptr, o, 0x20);
                if (oshape != 0u && DS_FIELD_R(u8, oshape, 0x26) != 0 &&
                    func_01ff84bc(shape, oshape) != 0) {
                    kind = (u32)DS_FIELD_R(u16, o, 0xc);
                    if (kind & KIND_BIT1) {
                        type = (u32)DS_FIELD_R(u8, o, 0x6bb);
                        if (type < SKIPPED_TYPE_MIN || type > SKIPPED_TYPE_MAX) {
                            s32 ret = DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self);
                            DS_VCALL(o, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32),
                                     o, self, ret, OVERLAP_CODE);
                        }
                    } else if (kind & KIND_BIT2) {
                        s32 ret = DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self);
                        DS_VCALL(o, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32),
                                 o, self, ret, OVERLAP_CODE);
                    }
                }
            }
        }
        func_02055630(it);
    }

    /* Restore the shape position. */
    DS_FIELD_W(s32, shape, 0x4, DS_FIELD_R(s32, shape, 0x4) - dx);
    DS_FIELD_W(s32, shape, 0x8, DS_FIELD_R(s32, shape, 0x8) - dy);
    DS_FIELD_W(s32, shape, 0xc, DS_FIELD_R(s32, shape, 0xc) - dz);
    ds_stack_restore(mark);
}
