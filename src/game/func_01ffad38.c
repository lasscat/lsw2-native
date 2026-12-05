/* Converted from lsw2-cpp (func_01ffad38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct AnmObj {
    s32 frame;
    s32 ratio;
} AnmObj;

typedef struct Anim {
    ds_ptr anm;
    u16 pad4;
    u16 active : 1;
    u16 wrapped : 1;
    u16 mode : 1;
    u16 reverse : 1;
} Anim;

typedef struct Event {
    u16 frame;
    u16 type;
    u16 val;
} Event;

typedef struct Self {
    u8 pad0[0x20];
    u8 renderObj[0x54];
    Anim anims[5];
    u8 pad9C[4];
    ds_ptr events;
    s32 speed;
    s32 blend;
    u8 padAC[4];
    u8 b0;
    u8 eventIdx;
    u16 fade : 1;
    u16 blending : 1;
} Self;

DS_STATIC_ASSERT(sizeof(Anim) == 8, "Anim must be 8 bytes");
DS_STATIC_ASSERT(sizeof(Event) == 6, "Event must be 6 bytes");
DS_STATIC_ASSERT(sizeof(Self) == 0xb4, "Self must be 0xb4 bytes");
DS_STATIC_ASSERT(offsetof(Self, anims) == 0x74, "Self.anims must be at 0x74");
DS_STATIC_ASSERT(offsetof(Self, events) == 0xa0, "Self.events must be at 0xa0");
DS_STATIC_ASSERT(offsetof(Self, blend) == 0xa8, "Self.blend must be at 0xa8");
DS_STATIC_ASSERT(offsetof(Self, b0) == 0xb0, "Self.b0 must be at 0xb0");

enum {
    NUM_ANIMS  = 5,      /* animation slots at self->anims */
    FX_ONE     = 0x1000, /* 1.0 in 20.12 fixed point */
    FX_HALF    = 0x800,  /* rounding term for the 20.12 multiply */
    FX_SHIFT   = 12,
    BLEND_STEP = 0x400,  /* blend weight added per call (1/4) */
    B0_RESET   = 0xFF    /* value stored to b0 when anim 0 wrapped in mode 1 */
};

static inline s32 fire_event(ds_ptr self_va, const Event *e, ds_ptr other_va) {
    return func_0209fa28(self_va, (s32)e->type, (u32)e->val, other_va);
}

/*
 * Per-tick animation update.
 * 1. step = dt * self->speed in 20.12 fixed point (rounded). Each active
 *    animation slot records its integer frame before advancing, then is
 *    advanced by func_0209f30c with +step, or -step if its reverse bit is set.
 * 2. If slot 0 is not active, stop. With an event table, a wrap of slot 0
 *    (wrapped and mode bits) sets b0 = 0xFF and rewinds eventIdx to 0. If
 *    slot 0's integer frame changed, every event whose frame is <= the
 *    current frame is passed to func_0209fa28 (type, val, other); a return of
 *    1 re-reads the frame, otherwise eventIdx moves to the next event.
 * 3. While blending is set and slot 1 holds an animation, the blend weight
 *    rises by 1/4 per call: slot 1 ratio = 1 - blend, slot 0 ratio = blend.
 *    On reaching 1.0, slot 0 gets the full ratio, slot 1's animation is
 *    removed from the render object and the slot released by func_0209f2cc,
 *    and blend is reset to 0.
 * Field names are guessed from usage.
 */
void func_01ffad38(ds_ptr self_va, s32 dt, ds_ptr other_va, ...) {
    Self *self = DS_PTR(Self, self_va);
    s32 d;
    s32 step;
    s32 frames[NUM_ANIMS];
    s32 i;
    u32 cur;

    step = (s32)(((s64)dt * self->speed + FX_HALF) >> FX_SHIFT);
    for (i = 0; i < NUM_ANIMS; i++) {
        Anim *a = &self->anims[i];
        if (a->active == 1u) {
            ds_ptr anim_va = self_va + 0x74u + (u32)i * (u32)sizeof(Anim);
            frames[i] = DS_PTR(const AnmObj, a->anm)->frame >> FX_SHIFT;
            d         = (a->reverse == 1u) ? -step : step;
            func_0209f30c(anim_va, d);
        }
    }
    if (self->anims[0].active != 1u) {
        return;
    }
    if (self->events != 0u) {
        const Event *events = DS_PTR(const Event, self->events);
        if (self->anims[0].wrapped == 1u && self->anims[0].mode == 1u) {
            self->b0       = B0_RESET;
            self->eventIdx = 0;
        }
        cur = (u32)(DS_PTR(const AnmObj, self->anims[0].anm)->frame >> FX_SHIFT);
        if ((s32)cur != frames[0]) {
            while (cur >= events[self->eventIdx].frame) {
                if (fire_event(self_va, &events[self->eventIdx], other_va) == 1) {
                    cur = (u32)(DS_PTR(const AnmObj, self->anims[0].anm)->frame >> FX_SHIFT);
                } else {
                    self->eventIdx++;
                }
            }
        }
    }
    if (self->blending != 1u) {
        return;
    }
    if (self->anims[1].anm == 0u) {
        return;
    }
    if (self->blend >= FX_ONE) {
        return;
    }
    self->blend += BLEND_STEP;
    if (self->blend >= FX_ONE) {
        DS_PTR(AnmObj, self->anims[0].anm)->ratio = FX_ONE;
        NNS_G3dRenderObjRemoveAnmObj(self_va + 0x20u, (s32)self->anims[1].anm);
        func_0209f2cc(self_va + 0x7cu);
        self->blend = 0;
    } else {
        DS_PTR(AnmObj, self->anims[1].anm)->ratio = FX_ONE - self->blend;
        DS_PTR(AnmObj, self->anims[0].anm)->ratio = self->blend;
    }
}
