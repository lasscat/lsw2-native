/* Converted from lsw2-cpp (func_020281dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct H {
    u16 v;} H;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Entity {
    ds_ptr vtable;
    u8 pad04[0x3c];
    u8 f40;
    u8 pad41[0x1f];
    Vec3 vel;
    u8 pad6c[0x44];
    Vec3 pos;
    u8 padbc[0xe];
    H angle;
    u8 padcc[0x82];
    u16 b0 : 1;
    u16 b1 : 1;
    u16 rest : 14;} Entity;

void func_020281dc(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr stack_mark;
    ds_ptr out_va;
    ds_ptr vec_va;
    Vec3 *out;
    Vec3 *vec;
    s64 t;
    s32 sq;
    s32 q;
    Entity *e0;
    Entity *e1;

    if (arg0 == 0u || arg1 == 0u) {
        return;
    }
    e0 = DS_PTR(Entity, arg0);
    e1 = DS_PTR(Entity, arg1);

    func_0202915c((s32) arg0, (s32) arg1);

    if (e1->f40 != 0) {
        DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 43, 0, 1, 0);
        func_02029468((s32) arg1);
        return;
    }

    {
    s32 dx = e0->pos.x - e1->pos.x;
    s32 dy = e0->pos.y - e1->pos.y;
    s32 dz = e0->pos.z - e1->pos.z;
    t      = (s64) dz * dz;
    t += (s64) dx * dx + (s64) dy * dy;

    /* ARM 0x0050-0x0084: W16 SQRTCNT, W64 SQRT_PARAM (t<<2), R16 SQRTCNT busy
     * poll, R32 SQRT_RESULT. r2 literal .word 0x40002b0. */
    DS_MMIO_W16(0x040002b0u, 1);
    DS_MMIO_W64(0x040002b8u, t << 2);
    while (DS_MMIO_R16(0x040002b0u) & 0x8000) {
    }
    sq = (s32) DS_MMIO_R32(0x040002b4u);

    q = FX_Div(0x1000, ((sq + 1) >> 1) + 0x1000);

    /* out(sp+0x10) and vec(sp+0x4) are ARM stack locals whose DS addresses are
     * passed to func_02028fb0 (r0/r1); third arg is the +0xca angle halfword. */
    stack_mark = ds_stack_mark();
    vec_va = ds_stack_alloc((u32) sizeof(Vec3));
    out_va = ds_stack_alloc((u32) sizeof(Vec3));
    vec = DS_PTR(Vec3, vec_va);
    out = DS_PTR(Vec3, out_va);
    vec->x = 0;
    vec->y = (s32) (((s64) q * 0x1800 + 0x800) >> 12);
    vec->z = (s32) ((((s64) q << 12) + 0x800) >> 12);

    func_02028fb0(out_va, vec_va, e0->angle.v);

    e1->vel.x += out->x;
    e1->vel.y += out->y;
    e1->vel.z += out->z;
    ds_stack_restore(stack_mark);

    if (e1->b1 == 1) {
        DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 42, 0, 1, 0);
    }
    }
}
