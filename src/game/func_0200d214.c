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
    return *(Angle *) &o->ang;
}

void func_0200d214(ds_ptr self, s32 arg1, ...) {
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
    s32 nz;
    s32 z2;
    s32 xc;
    s32 zc;

    if (self->held != 0) {
        b = self->hold_count - 1;
        self->hold_count = b;
        if ((b & 0xff) == 0) {
            self->flags |= 2;
        }
        return;
    }
    self->timer -= 1;
    t = self->timer;
    if (t > 0xf) {
        if ((s32) t % 15 == 0) {
            func_020b9584(0x6a, &self->pos);
        }
    } else {
        if ((s32) t % 5 == 0) {
            func_020b9584(0x6a, &self->pos);
        }
    }
    if (self->timer == 0xf) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 1, 1, 0);
    }
    if (self->timer == 0) {
        func_0200cef4(self);
    }
    if (self->mode != 0) {
        self->f84 = 0x18;
    }
    if (self->mode == 2) {
        obj = self->target;
        if (obj != 0 && (obj->flags & 2) != 2 && (obj->flags & 0x800) != 0x800) {
            s = DS_ADDR(data_020f88c4)[(obj->ang >> 4) * 2];
            c = DS_ADDR(data_020f88c4)[(obj->ang >> 4) * 2 + 1];
            x = self->rel.x;
            z = self->rel.z;
            nx = fxmul(z, s);
            xc = fxmul(x, c);
            nx += xc;
            x = fxmul(x, s);
            zc = fxmul(z, c);
            x = -(x - zc);
            rot.x = nx;
            rot.y = self->rel.y;
            rot.z = x;
            vec_add(&pos, &obj->pos, &rot);
            if (vec_ne(&self->pos, &pos)) {
                vec_set(&self->pos, &pos);
                self->pos_dirty = 1;
            }
            ang = get_ang(self->target);
            if (self->ang != ang.v) {
                self->ang = ang.v;
                self->ang_dirty = 1;
            }
        } else {
            self->mode = 0;
            self->flags |= 0x20;
        }
    }
    func_02010384(self, arg1);
}
