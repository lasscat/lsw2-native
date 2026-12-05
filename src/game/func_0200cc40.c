/* Converted from lsw2-cpp (func_0200cc40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

/* Exact ARM32 layout of the callback's object; fields are reached only through
 * DS_FIELD_R/W because `self`/`other` are 32-bit NDS virtual addresses. */
typedef struct Ent {
    ds_ptr vtable;       /* +0x000 */
    u8 pad4[4];          /* +0x004 */
    u32 flags;           /* +0x008 */
    u16 state;           /* +0x00c */
    u8 pade[0xb0 - 0xe];
    Vec3 pos;            /* +0x0b0 / +0x0b4 / +0x0b8 */
    u8 padbc[0xca - 0xbc];
    u16 ang;             /* +0x0ca */
    u8 padcc[0x1bc - 0xcc];
    s32 id;              /* +0x1bc */
    u8 has_slot;         /* +0x1c0 */
    u8 pad1c1;           /* +0x1c1 */
    u8 busy;             /* +0x1c2 */
    u8 pad1c3[5];        /* +0x1c3 */
    s32 mode;            /* +0x1c8 */
    Vec3 rel;            /* +0x1cc / +0x1d0 / +0x1d4 */
    u16 rel_ang;         /* +0x1d8 */
    u8 pad1da[2];        /* +0x1da */
    ds_ptr target;       /* +0x1dc */
} Ent;

enum {
    MODE_NO_TARGET = 1,
    MODE_TARGET    = 2
};

/* data_020f88c4 is a table of 16-bit sines/cosines. The ARM forms the byte
 * offsets with two lsl #1 shifts: r3 = (idx << 1) << 1 for sine and
 * r1 = ((idx << 1) + 1) << 1 for cosine (ldrsh at [r2,r3] / [r2,r1]). */
static inline s16 sin_idx(s32 idx) {
    s32 off = (idx << 1) << 1;
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) off);
}
static inline s16 cos_idx(s32 idx) {
    s32 off = ((idx << 1) + 1) << 1;
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) off);
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    d->z = a->z - b->z;
    d->y = a->y - b->y;
    d->x = a->x - b->x;
}

/* msr SP_hyp,r1 is objdump's BLX r1: preceding ldr r1,[r1,#8] = slot 0x08. */
static inline s32 get_id(ds_ptr o) {
    return DS_VCALL(o, 0x08u, s32 (*)(ds_ptr), o);
}

void func_0200cc40(ds_ptr self, ds_ptr arg1_va) {
    ds_ptr other;
    Vec3 self_pos;
    Vec3 other_pos;
    Vec3 diff;
    u16 ang;
    s32 idx;
    s32 sin_v;
    s32 cos_v;
    s32 x;
    s32 z;
    s32 nx;
    s32 nz;
    u32 slot_idx;
    u32 slot_off;

    if (self == 0) {
        return;
    }
    if (DS_FIELD_R(s32, self, 0x1c8u) != 0) {
        return;
    }

    other = DS_FIELD_R(ds_ptr, arg1_va, 0u);
    if (other != 0) {
        /* ARM: ldr r0,[pc,#488] ; ldr r0,[r0,r1,lsl #2]. Make the lsl #2
         * stride explicit (factor 4) before the guarded comparison. */
        slot_idx = (u32) DS_FIELD_R(s32, self, 0x1bcu);
        slot_off = slot_idx << 2;
        /* state==1 && has_slot && other == slot[id] -> early return. */
        if (DS_FIELD_R(u16, other, 0xc) == 1 &&
            DS_FIELD_R(u8, self, 0x1c0u) != 0 &&
            other == DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), slot_off)) {
            return;
        }
        if (DS_FIELD_R(s32, self, 0x1bcu) == get_id(other)) {
            return;
        }
        if (DS_FIELD_R(u8, self, 0x1c2u) != 0) {
            DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) & ~0x20u);
            func_0200cef4(self);
            return;
        }

        DS_FIELD_W(s32, self, 0x1c8u, MODE_TARGET);
        DS_FIELD_W(ds_ptr, self, 0x1dcu, other);

        /* rel = self->pos - other->pos (word components in x,y,z order). */
        self_pos.x = DS_FIELD_R(s32, self, 0xb0u);
        self_pos.y = DS_FIELD_R(s32, self, 0xb4u);
        self_pos.z = DS_FIELD_R(s32, self, 0xb8u);
        other_pos.x = DS_FIELD_R(s32, other, 0xb0u);
        other_pos.y = DS_FIELD_R(s32, other, 0xb4u);
        other_pos.z = DS_FIELD_R(s32, other, 0xb8u);
        vec_sub(&diff, &self_pos, &other_pos);
        /* Inlined (no new helper): store diff into rel at self+0x1cc. */
        DS_FIELD_W(s32, self, 0x1ccu, diff.x);
        DS_FIELD_W(s32, self, 0x1d0u, diff.y);
        DS_FIELD_W(s32, self, 0x1d4u, diff.z);

        ang = DS_FIELD_R(u16, other, 0xcau);
        DS_FIELD_W(u16, self, 0x1d8u, ang);
        /* rsb/lsl#16/lsr#16/asr#4: idx = (s32)(u16)(-ang) >> 4. */
        idx = (s32)(u16)(-ang) >> 4;
        sin_v = sin_idx(idx);
        cos_v = cos_idx(idx);
        x = DS_FIELD_R(s32, self, 0x1ccu);
        z = DS_FIELD_R(s32, self, 0x1d4u);
        /* The smull/adds/adc/lsr#12/orr chains are 64-bit (a*b + 0x800)>>12. */
        nx = (s32)(((s64)x * cos_v + 0x800) >> 12);
        nx += (s32)(((s64)z * sin_v + 0x800) >> 12);
        nz = (s32)(((s64)z * cos_v + 0x800) >> 12);
        nz -= (s32)(((s64)x * sin_v + 0x800) >> 12);
        DS_FIELD_W(s32, self, 0x1ccu, nx);
        DS_FIELD_W(s32, self, 0x1d4u, nz);
    } else {
        if (DS_FIELD_R(u8, self, 0x1c2u) != 0) {
            DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) & ~0x20u);
            func_0200cef4(self);
            return;
        }
        DS_FIELD_W(s32, self, 0x1c8u, MODE_NO_TARGET);
        DS_FIELD_W(s32, self, 0x1ccu, DS_FIELD_R(s32, self, 0xb0u));
        DS_FIELD_W(s32, self, 0x1d0u, DS_FIELD_R(s32, self, 0xb4u));
        DS_FIELD_W(s32, self, 0x1d4u, DS_FIELD_R(s32, self, 0xb8u));
        DS_FIELD_W(u16, self, 0x1d8u, 0);
    }

    /* Common tail at 0x22c: clear flag 0x20 on every non-early-return path. */
    DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) & ~0x20u);
}
