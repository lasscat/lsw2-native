/* Converted from lsw2-cpp (func_02069f00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Model to DS_VCALL */

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s32 v;} Val;

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    HalfWord cur;
    HalfWord next;} HwPair;

typedef struct {
    u8 pad0[0x28];
    ds_ptr f28;
    u8 pad1[0x34 - 0x2c];
    Val f34;
    u8 pad2[0x82 - 0x38];
    HalfWord f82;
    u8 pad3[0x84 - 0x84];
    u16 f84;} Obj;

typedef struct {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s16 f3c;
    s16 f3e;
    s16 f40;
    u8 gap[2];
    u8 f44;
    u8 f45;} Cfg;

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

void func_02069f00(ds_ptr self) {
    Vec3 pos;
    Vec3 zero;
    Val scale;
    s32 out;
    Val color;
    HwPair hw;
    void *mgr;
    Vec3 *pp;
    ds_ptr obj;

    func_020ac278(DS_ADDR(data_027e0874), 5, 0);
    func_02053ee8(DS_ADDR(data_02101b98), 3, 0);
    func_020534f4(self + 0x38, 1, 2, data_020ede9c);
    func_0205365c((s32 *) (self + 0x38), 0);
    func_02065600(self + 0x50, 3);
    func_02065658(self + 0x50, self + 0x38);
    func_0206653c(1, 0, 6, 1, 7, 7, 0);
    func_0206653c(0, 0, 7, 7, 7, 7, 0);
    func_0206574c(self + 0x50, 3, -1);
    func_02065be8(self + 0x50, 1, 0x80, 0x50, (s32) func_02066708(2), 1);
    func_020a99bc(func_020aaeb4(), 0);

    pos.x = 0;
    pos.y = 0;
    pos.z = 0xf700;
    pp = &pos;
    mgr = func_020aaeb4();
    if (vec_ne((Vec3 *) ((u8 *) mgr + 0x28), pp)) {
        vec_set((Vec3 *) ((u8 *) mgr + 0x28), pp);
        *(u8 *) ((u8 *) mgr + 0x49) = 1;
    }

    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    func_020a019c(func_020aaeb4(), &zero);
    scale.v = 0x1000;
    func_020a0440(func_020aaeb4(), scale, DS_ADDR(data_021027f8)[0x2a]);
    color.v = 0x199;
    func_020ad13c(&out, (s32 *) ((u8 *) func_020aaeb4() + 0x4c), color);
    self->f34.v = out;

    hw.cur = *func_020a9888(func_020aaeb4());
    hw.next.v = 0x26b5;
    self->f82 = hw.cur;
    func_020a9890(func_020aaeb4(), hw.next);

    obj = (ds_ptr) func_0205e80c(0x1bc, 0, 4);
    if (obj != NULL) {
        Cfg cfg;
        cfg.f24 = 0;
        cfg.f28 = 0;
        cfg.f2c = 0;
        cfg.f30 = 0x1000;
        cfg.f34 = 0x1000;
        cfg.f38 = 0x1000;
        cfg.f3c = 0;
        cfg.f3e = 0;
        cfg.f40 = 0;
        cfg.f44 = 1;
        cfg.f45 = 1;
        obj = (ds_ptr) func_0200ff50(obj, 4, 0x265, 0, &cfg);
    }
    self->f28 = obj;
    DS_VCALL(self->f28, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->f28, 0x8a, 1, 1, 0);
    DS_VCALL(self->f28, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->f28, 0, 1, 1, 0);
    *(s32 *) (self + 0x18) = 0x3c;
    self->f84 = 1;
    func_020b90e4(0xa, 0xff);
}
