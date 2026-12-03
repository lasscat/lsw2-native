/* Converted from lsw2-cpp (func_020190b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u16 v;} H;

typedef struct {
    H h2, h3, h4, h5, h6, h7;
    H pitch, yaw;
    s32 scale;} L;

// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Target190b4 to DS_VCALL */

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 mulfx(s32 a, s32 k) {
    return (s32) (((s64) a * k + 0x800) >> 12);
}

static inline void vec_add(Vec3 *a, const Vec3 *b) {
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    a->x  = x;
    a->y  = y;
    a->z  = z;
}

static inline void vec_scale(Vec3 *o, const Vec3 *a, s32 k) {
    s32 z = mulfx(a->z, k);
    s32 y = mulfx(a->y, k);
    s32 x = mulfx(a->x, k);
    o->x  = x;
    o->y  = y;
    o->z  = z;
}

static inline void set_yaw(u8 *o, H a) {
    if (DS_FIELD_R(u16, o, 0xc8) != a.v) {
        DS_FIELD_W(u16, o, 0xc8, a.v);
        DS_FIELD_W(u8, o, 0xd0, 1);
    }
}

static inline void set_pitch(u8 *o, H a) {
    if (DS_FIELD_R(u16, o, 0xca) != a.v) {
        DS_FIELD_W(u16, o, 0xca, a.v);
        DS_FIELD_W(u8, o, 0xd0, 1);
    }
}

void func_020190b4(ds_ptr self, ds_ptr tgt, u32 step) {
    Vec3 out, in, d;
    L l;
    s32 mode;
    u16 k, hv;
    f64 c;
    u32 len;

    if (func_0204a880(tgt + 0x5ce) == 0) {
        DS_FIELD_W(s32, self, 0x1bc, DS_VCALL(tgt, 0x08u, s32 (*)(ds_ptr), tgt));
        DS_FIELD_W(u8, self, 0x1c2, 0);
        DS_FIELD_W(s32, self, 0x84, 6);
    } else {
        DS_FIELD_W(s32, self, 0x1bc, DS_FIELD_R(u8, tgt, 0x5da));
        DS_FIELD_W(u8, self, 0x1c2, 1);
        DS_FIELD_W(s32, self, 0x84, 5);
    }
    c = 0.1;
    k = 0x8000;
    l.h6.v = k;
    l.h7.v = DS_FIELD_R(u16, self, 0xca) + k;
    hv = l.h7.v;
    DS_FIELD_W(u16, tgt, 0x6b4, hv);
    l.h4.v = k;
    l.h3.v = hv;
    func_02007f24(&l.scale, c);
    l.h5.v = k;
    {
        s32 z = mulfx(DS_FIELD_R(s32, self, 0x68), l.scale);
        s32 y = mulfx(DS_FIELD_R(s32, self, 0x64), l.scale);
        s32 x = mulfx(DS_FIELD_R(s32, self, 0x60), l.scale);
        DS_FIELD_R(s32, tgt, 0x60) += x;
        DS_FIELD_R(s32, tgt, 0x64) += y;
        DS_FIELD_R(s32, tgt, 0x68) += z;
    }
    l.yaw.v = DS_FIELD_R(u16, self, 0xc8);
    l.h2.v = k;
    l.pitch.v = DS_FIELD_R(u16, self, 0xca) + k;
    func_02098478(&l.yaw.v, step);
    func_02098478(&l.pitch.v, step);
    set_yaw(self, l.yaw);
    set_pitch(self, l.pitch);
    len = DS_ADDR(data_020f4d10)[DS_FIELD_R(u8, self, 0x1c3) * 12] << 8;
    if (DS_FIELD_R(u8, self, 0xd0) != 0) {
        DS_FIELD_W(u8, self, 0xd1, 1);
        DS_FIELD_W(u8, self, 0xd0, 0);
        func_01ffa6f8(self + 0x8c, self + 0xc8);
    }
    in.x = 0;
    in.y = 0;
    in.z = len;
    func_01ffa958(&out, self + 0x8c, &in);
    vec_set((Vec3 *) (self + 0x60), &out);
    func_020b95bc(0x88, tgt);
}
