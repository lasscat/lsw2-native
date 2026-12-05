/* Converted from lsw2-cpp (func_0200d214) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u16 v;} Angle;

// Partial interface: unknown virtuals keep their observed vtable slots.
// Field layout follows the same-TU neighbour func_0200cc40.
typedef struct Ent {
    ds_ptr vtable;
    u8 pad4[4];
    u32 flags;
    u8 padc[0x84 - 0xc];
    s32 f84;
    u8 pad88[0xb0 - 0x88];
    Vec3 pos;
    u8 padbc[0xca - 0xbc];
    u16 ang;
    u8 padcc[0xd0 - 0xcc];
    u8 ang_dirty;
    u8 pos_dirty;
    u8 padd2[0x1bc - 0xd2];
    s32 id;
    u8 has_slot;
    u8 held;
    u8 busy;
    u8 pad1c3;
    u16 timer;
    u8 hold_count;
    u8 pad1c7;
    s32 mode;
    Vec3 rel;
    u16 rel_ang;
    u8 pad1da[2];
    ds_ptr target;} Ent;

// Interleaved fx16 sine/cosine pairs indexed by a 12-bit angle index.

static inline s32 fxmul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline void vec_add(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 x = a->x + b->x;
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x == b->x && a->y == b->y && a->z == b->z) {
        return 0;
    }
    return 1;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline Angle get_ang(ds_ptr o) {
    return DS_FIELD_R(Angle, o, 0xca);
}

void func_0200d214(ds_ptr self, s32 arg1, ...) {
    Ent *e = (self != 0u) ? DS_PTR(Ent, self) : NULL;
    Ent *obj_e;
    u32 t;
    s32 b;
    ds_ptr obj;
    Vec3 pos;
    Vec3 rot;
    Angle ang;
    s32 s;
    s32 c;
    s32 x;
    s32 z;
    s32 nx;
    s32 xc;
    s32 zc;

    if (e->held != 0) {
        b = (s32) e->hold_count - 1;
        e->hold_count = (u8) b;
        if ((b & 0xff) == 0) {
            e->flags |= 2;
        }
        return;
    }
    e->timer = (u16) (e->timer - 1);
    t = e->timer;
    if (t > 0xf) {
        if ((s32) t % 15 == 0) {
            func_020b9584(0x6a, (ds_ptr) (self + (u32) 0xb0));
        }
    } else {
        if ((s32) t % 5 == 0) {
            func_020b9584(0x6a, (ds_ptr) (self + (u32) 0xb0));
        }
    }
    if (e->timer == 0xf) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 1, 1, 0);
    }
    if (e->timer == 0) {
        func_0200cef4(self);
    }
    if (e->mode != 0) {
        e->f84 = 0x18;
    }
    if (e->mode == 2) {
        obj = e->target;
        obj_e = (obj != 0u) ? DS_PTR(Ent, obj) : NULL;
        if (obj != 0u && (obj_e->flags & 2) != 2 && (obj_e->flags & 0x800) != 0x800) {
            s = DS_FIELD_R(s32, DS_ADDR(data_020f88c4), (u32) (obj_e->ang >> 4) * 8u);
            c = DS_FIELD_R(s32, DS_ADDR(data_020f88c4), (u32) (obj_e->ang >> 4) * 8u + 4u);
            x = e->rel.x;
            z = e->rel.z;
            nx = fxmul(z, s);
            xc = fxmul(x, c);
            nx += xc;
            x = fxmul(x, s);
            zc = fxmul(z, c);
            x = -(x - zc);
            rot.x = nx;
            rot.y = e->rel.y;
            rot.z = x;
            vec_add(&pos, &obj_e->pos, &rot);
            if (vec_ne(&e->pos, &pos)) {
                vec_set(&e->pos, &pos);
                e->pos_dirty = 1;
            }
            ang = get_ang(e->target);
            if (e->ang != ang.v) {
                e->ang = ang.v;
                e->ang_dirty = 1;
            }
        } else {
            e->mode = 0;
            e->flags |= 0x20;
        }
    }
    func_02010384(self, arg1);
}
