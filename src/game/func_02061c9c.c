/* Converted from lsw2-cpp (func_02061c9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02061c9c (0x02061c9c, 624 bytes)
 *
 * Initialiser for a 0x2c byte object that func_020610e4 allocates and
 * forwards here with its remaining arguments; returns the object.
 *
 * 1. Clears the two Vec3 fields at 0x10/0x1c and the word at 0x28.
 * 2. Bails out (object left otherwise untouched) once the global counter
 *    DS_GLOBAL(u8, data_021042c4) exceeds MAX_INSTANCES; the counter is incremented below
 *    on every successful initialisation.
 * 3. Allocates a one-entry array of 0x2c byte Elem records
 *    (func_0205e818, then func_020e4600 runs func_02061f0c, which zeroes
 *    a record, over each entry) and fills entry 'cur' from the arguments:
 *    two Vec3 copies, a3/a4, FX_Div(FX_ONE, a3) (fx12 reciprocal) and,
 *    via the hardware divider, (FX_ONE * FX_ONE) / (a3 - a4).
 *    The divide is started early and its result collected at the end.
 * 4. Copies vecA into the object, registers the object with the manager at
 *    data_027e03a0 (virtual slot 2) and with data_027e0410 (func_02055700).
 *
 * The fourth argument is a one-word structure passed by value (see
 * func_020610e4), hence the "push {r0, r1, r2, r3}" home area; a3/a4 are the
 * plain s32 values saved at sp+0x34 / sp+0x38 by that push.
 */

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    Vec3 f00;
    s32 f0C;
    s32 f10;
    Vec3 f14;
    s32 f20;
    s32 f24;
    s32 f28;} Elem;

typedef struct {
    ds_ptr elems;
    u16 count;
    u16 cur;
    s32 f08;
    u16 f0C;
    u8 f0E;
    Vec3 f10;
    Vec3 f1C;
    s32 f28;} Obj;

typedef void (*MgrAddFn)(ds_ptr, ds_ptr);

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_clear(Vec3 *v) {
    Vec3 zero;
    Vec3 *p = &zero;

    p->x = 0;
    p->y = 0;
    p->z = 0;
    vec_set(v, p);
}

enum {
    DIVCNT_BUSY   = 0x8000,
    FX_ONE        = 0x1000,
    MAX_INSTANCES = 100,
};

/* ARM 0x170: W16 0x04000280=0; W32 0x04000290=0x1000000;
 * 0x180/0x188: W32 0x04000298=(f10-f0C), W32 0x0400029c=0 (W64 covers both). */
static inline void div_start(u32 numer, u32 denom) {
    DS_MMIO_W16(DS_REG_DIVCNT, 0);
    DS_MMIO_W32(DS_REG_DIV_NUMER, numer);
    DS_MMIO_W64(DS_REG_DIV_DENOM, denom);
}

ds_ptr func_02061c9c(ds_ptr self_va, ds_ptr vecA, ds_ptr vecB, s32 a3, s32 a4) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr p;
    Elem *e;
    u16 n;

    self->f10.x = 0;
    self->f10.y = 0;
    self->f10.z = 0;
    self->f1C.x = 0;
    self->f1C.y = 0;
    self->f1C.z = 0;
    self->f28   = 0;
    if (DS_GLOBAL(u8, data_021042c4) > MAX_INSTANCES) {
        return self_va;
    }
    self->f0C   = 0xffff;
    self->f08   = 0;
    self->count = 1;
    self->cur   = 0;
    n           = self->count;
    p           = func_0205e818((u32) (n * sizeof(Elem)), 3, 4);
    if (p != 0) {
        p = func_020e4600(p, n, (u32) sizeof(Elem), 0,
                          DS_ADDR(func_02061f0c), 0);
    }
    self->elems = p;
    e = DS_PTR(Elem, self->elems) + self->cur;
    vec_set(&e->f00, DS_PTR(Vec3, vecA));
    vec_set(&e->f14, DS_PTR(Vec3, vecB));
    e->f10 = a3;                       /* ARM 0x124: ldr r1,[sp,#0x34]; str [r0,#16] */
    e->f0C = a4;                       /* ARM 0x120/0x138: ldr ip,[sp,#0x38]; str [r2,#12] */
    e->f20 = FX_Div(FX_ONE, a3);       /* ARM 0x13c: bl FX_Div; str [r2,#32] */
    div_start((u32) (FX_ONE * FX_ONE), (u32) (e->f10 - e->f0C)); /* ARM 0x170..0x188 */
    self->f0E = 0;                     /* ARM 0x18c: strb r3,[r6,#14] */
    vec_clear(&self->f10);             /* ARM 0x190..0x1bc */
    vec_set(&self->f1C, DS_PTR(Vec3, vecA));
    /* ARM 0x1e4..0x1f4: r0=mgr VA, r1=self, r2=mgr->vt, r2=vt[2], call (mgr,self). */
    DS_VCALL(DS_ADDR(data_027e03a0), 0x08, MgrAddFn,
             DS_ADDR(data_027e03a0), self_va);
    func_02055700(DS_ADDR(data_027e0410), self_va); /* ARM 0x1f8..0x200 */
    DS_GLOBAL(u8, data_021042c4)++;                 /* ARM 0x204..0x210 */

    /* Divider runs in parallel with the work above; the ARM busy-wait is here
     * (0x214..0x220) and the ldr result at 0x23c, so keep this exact order. */
    while (DS_MMIO_R16(DS_REG_DIVCNT) & DIVCNT_BUSY) {
    }
    e->f24 = (s32) DS_MMIO_R32(DS_REG_DIV_RESULT); /* ARM 0x23c..0x240: str [r1,#36] */
    return self_va;
}
