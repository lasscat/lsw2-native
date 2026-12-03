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

/* XZ distance returned by func_02007eb4 (CP square root). A class with a
 * declared copy constructor is returned through a hidden pointer in r0, so the
 * result lives in a stack temporary that the inlined comparison reads through
 * `this`. */
class Dist {
public:
    s32 v;
    Dist(const Dist &other);
    bool operator>(const Dist &o) const {
        return v > o.v;
    }
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;

}

/* Flips curPoint between pointA and pointB, then, for every live actor, picks
 * pointA when the actor is farther from posA than from posB (else pointB), and
 * stores the position of the chosen point (func_020906a8) into p->pos. */
void func_0203bad0(ds_ptr p_va) {
    Path *p = (p_va != 0u) ? DS_PTR(Path, p_va) : NULL;
    Vec3 posA;
    Vec3 posB;
    Vec3 apos;
    Vec3 out;
    u32 i;
    s32 n;
    void *f68;

    if (p->curPoint == p->pointB) {
        p->curPoint = p->pointA;
    } else {
        p->curPoint = p->pointB;
    }
    func_020906a8(&posA, data_0210930c.f68, p->pointA, 0);
    func_020906a8(&posB, data_0210930c.f68, p->pointB, 0);
    for (i = 0; i < DS_GLOBAL(State, data_021027f8).count; i++) {
        Actor *a = DS_GLOBAL(Global, data_0210930c).actors[i];
        if (a != NULL) {
            apos.x = a->pos.x;
            apos.y = a->pos.y;
            apos.z = a->pos.z;
            if (func_02007eb4(&apos, &posA) > func_02007eb4(&apos, &posB)) {
                p->curPoint = p->pointA;
            } else {
                p->curPoint = p->pointB;
            }
        }
    }
    n = func_020906ec(DS_GLOBAL(Global, data_0210930c).f68, p->curPoint);
    f68 = DS_GLOBAL(Global, data_0210930c).f68;
    func_020906a8(&out, f68, p->curPoint, func_02062ae4((u16)(n - 1)));
    vec_set(&p->pos, &out);
}

}
