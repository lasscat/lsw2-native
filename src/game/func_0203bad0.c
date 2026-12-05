/* Converted from lsw2-cpp (func_0203bad0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad0[0xB0];
    Vec3 pos;} Actor;

typedef struct {
    u8 pad0[0x4C];
    ds_ptr actors[4];
    u8 pad1[0x68 - 0x5C];
    ds_ptr f68;} Global;

typedef struct {
    u8 pad0[0x29];
    u8 count;} State;

typedef struct {
    u8 pad0[0x10];
    s32 pointA;
    s32 pointB;
    s32 curPoint;
    u8 pad1[0x34 - 0x1C];
    Vec3 pos;} Path;

/* XZ distance returned by func_02007eb4 via its hidden DS return pointer. */
typedef struct {
    s32 v;} Dist;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* Flips curPoint between pointA and pointB, then, for every live actor, picks
 * pointA when the actor is farther from posA than from posB (else pointB), and
 * stores the position of the chosen point (func_020906a8) into p->pos. */
void func_0203bad0(ds_ptr p_va) {
    Path *p = DS_PTR(Path, p_va);
    ds_ptr locals_mark = ds_stack_mark();
    ds_ptr posA_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr posB_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr apos_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr out_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr distA_va = ds_stack_alloc((u32)sizeof(Dist));
    ds_ptr distB_va = ds_stack_alloc((u32)sizeof(Dist));
    Vec3 *apos = DS_PTR(Vec3, apos_va);
    Vec3 *out = DS_PTR(Vec3, out_va);
    Dist *distA = DS_PTR(Dist, distA_va);
    Dist *distB = DS_PTR(Dist, distB_va);
    ds_ptr gbl_va = DS_ADDR(data_0210930c);
    ds_ptr f68;
    u32 i;
    u32 nActors = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29);
    s32 n;

    if (p->curPoint == p->pointB) {
        p->curPoint = p->pointA;
    } else {
        p->curPoint = p->pointB;
    }
    f68 = DS_FIELD_R(ds_ptr, gbl_va, 0x68);
    func_020906a8(posA_va, f68, p->pointA, 0);
    func_020906a8(posB_va, f68, p->pointB, 0);
    for (i = 0; i < nActors; i++) {
        ds_ptr a_va = DS_FIELD_R(ds_ptr, gbl_va, 0x4C + i * 4u);
        if (a_va != 0u) {
            Actor *a = DS_PTR(Actor, a_va);
            apos->x = a->pos.x;
            apos->y = a->pos.y;
            apos->z = a->pos.z;
            func_02007eb4(distB_va, apos_va, posB_va);
            func_02007eb4(distA_va, apos_va, posA_va);
            if (distA->v > distB->v) {
                p->curPoint = p->pointA;
            } else {
                p->curPoint = p->pointB;
            }
        }
    }
    n = func_020906ec(DS_FIELD_R(ds_ptr, gbl_va, 0x68), p->curPoint);
    f68 = DS_FIELD_R(ds_ptr, gbl_va, 0x68);
    func_020906a8(out_va, f68, p->curPoint, func_02062ae4((s32) (u16) (n - 1)));
    vec_set(&p->pos, out);
    ds_stack_restore(locals_mark);
}
