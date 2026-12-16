/* Converted from lsw2-cpp (func_02076008) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02076008: constructor (allocated 0x88 bytes by func_0205f574, case 0x32).
  * Stores the base vtable, the four caller arguments (+0x04..+0x10) and zeroes
  * the base fields, then stores the derived vtable and zeroes its own fields,
  * initialises the sub-object at +0x54 and sets +0x86 to 10. It then takes the
  * target object (+0x6ac) of the entry
  * DS_ADDR(data_02109358)[DS_ADDR(data_021027f8)[0x2a]], keeps it at +0x28 and
  * copies its position (+0xb0, three s32) and angles (+0xc8, three u16) to
  * +0x30 / +0x3c. Finally queues command 0x12 on DS_ADDR(data_02102900), calls
  * func_02063a90(0,0) and clears bit 15 of 0x04000304. */
enum {
    INIT_F86     = 10,
    CMD_12       = 0x12,
    SUB_OFF      = 0x54,
    POWCNT1_ADDR = 0x04000304,
    POWCNT1_SWAP = 0x8000
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u16 v;
} Half;

typedef struct {
    Half x;
    Half y;
    Half z;
} Ang3;

typedef struct Obj {
    u8 pad0[0xB0];
    Vec3 pos;
    u8 pad1[0xC8 - 0xBC];
    Ang3 ang;
    u8 pad2[0x6AC - 0xCE];
    ds_ptr target;
} Obj;

typedef struct {
    ds_ptr vtbl;    /* 0x00 */
    s32 a;          /* 0x04 */
    s32 b;          /* 0x08 */
    s32 c;          /* 0x0c */
    s32 d;          /* 0x10 */
    s32 f14;        /* 0x14 */
    s32 f18;        /* 0x18 */
    s32 f1c;        /* 0x1c */
    s32 f20;        /* 0x20 */
    s32 f24;        /* 0x24 */
    ds_ptr obj;     /* 0x28 */
    s32 f2c;        /* 0x2c */
    Vec3 pos;       /* 0x30 */
    Ang3 ang;       /* 0x3c */
    s32 f44;        /* 0x44 */
    s32 f48;        /* 0x48 */
    s32 f4c;        /* 0x4c */
    s32 f50;        /* 0x50 */
    s32 sub;        /* 0x54 */
    u8 pad[0x86 - 0x58];
    u16 f86;        /* 0x86 */
} Ctx;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void half_set(Half *d, Half v) {
    d->v = v.v;
}

ds_ptr func_02076008(ds_ptr self_va, s32 a, s32 b, s32 c, s32 d) {
    Ctx *self = DS_PTR(Ctx, self_va);
    Obj *target;
    u8 idx;
    u32 entry_off;
    ds_ptr entry_va;
    u16 powcnt1;

    self->vtbl    = DS_ADDR(data_020fe6d0);
    self->a       = a;
    self->b       = b;
    self->c       = c;
    self->d       = d;
    self->f14     = 0;
    self->f18     = 0;
    self->f1c     = 0;
    self->f20     = 0;
    self->f24     = 0;
    self->vtbl    = DS_ADDR(data_020fed34);
    self->obj     = 0;
    self->f2c     = 0;
    self->pos.x   = 0;
    self->pos.y   = 0;
    self->pos.z   = 0;
    self->ang.x.v = 0;
    self->ang.y.v = 0;
    self->ang.z.v = 0;
    self->f44     = 0;
    self->f48     = 0;
    self->f4c     = 0;
    self->f50     = 0;
    /* ARM: `add r0, r4, #84 @ 0x54` immediately before bl func_0206549c.
     * Use the evidenced numeric offset, not a new offsetof() expression. */
    func_0206549c(self_va + (u32) SUB_OFF);
    self->f86 = INIT_F86;
    idx = DS_PTR(const u8, DS_ADDR(data_021027f8))[0x2a];
    /* ARM: ldr r1, [r1, r2, lsl #2] - explicit 4-byte table stride. */
    entry_off = (u32) idx * 4u;
    entry_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), entry_off);
    self->obj = DS_PTR(const Obj, entry_va)->target;
    vec_set(&self->pos, &DS_PTR(const Obj, self->obj)->pos);
    target = DS_PTR(Obj, self->obj);
    half_set(&self->ang.x, target->ang.x);
    half_set(&self->ang.y, target->ang.y);
    half_set(&self->ang.z, target->ang.z);
    game_state_queue_slot_message(DS_ADDR(data_02102900), 0, CMD_12, 0);
    func_02063a90(0, 0);
    powcnt1 = DS_MMIO_R16(0x04000304u);
    DS_MMIO_W16(0x04000304u, (u16) (powcnt1 & (u16) ~POWCNT1_SWAP));
    return self_va;
}
