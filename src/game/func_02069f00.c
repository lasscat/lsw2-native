/* Converted from lsw2-cpp (func_02069f00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Model to DS_VCALL. */

typedef struct {
    u16 v;
} HalfWord;

typedef struct {
    s32 v;
} Val;

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    HalfWord cur;
    HalfWord next;
} HwPair;

typedef struct {
    u8 pad0[0x28];
    ds_ptr f28;
    u8 pad1[0x34 - 0x2c];
    Val f34;
    u8 pad2[0x82 - 0x38];
    HalfWord f82;
    u8 pad3[0x84 - 0x84];
    u16 f84;
} Obj;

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
    u8 f45;
} Cfg;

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
    ds_ptr mark = ds_stack_mark();
    ds_ptr zero_va = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr out_va = ds_stack_alloc((u32) sizeof(s32));
    ds_ptr cfg_va = ds_stack_alloc((u32) sizeof(Cfg));
    Vec3 *zero = DS_PTR(Vec3, zero_va);
    s32 *out = DS_PTR(s32, out_va);
    Cfg *cfg = DS_PTR(Cfg, cfg_va);
    Vec3 pos;
    Vec3 *pp;
    ds_ptr mgr;
    ds_ptr hwptr;
    ds_ptr obj;
    u16 hwcur;
    u16 hwnext;
    s32 scale;
    s32 color;

    func_020ac278(DS_ADDR(data_027e0874), 5, 0);
    func_02053ee8(DS_ADDR(data_02101b98), 3, 0);
    func_020534f4(self + (u32) 0x38u, 1, 2, DS_FIELD_R(u16, DS_ADDR(data_020ede9c), 0u));
    func_0205365c(self + (u32) 0x38u, 0);
    func_02065600(self + (u32) 0x50u, 3);
    func_02065658(self + (u32) 0x50u, self + (u32) 0x38u);
    func_0206653c(1, 0, 6, 1, 7, 7, 0);
    func_0206653c(0, 0, 7, 7, 7, 7, 0);
    func_0206574c(self + (u32) 0x50u, 3, -1);
    func_02065be8(self + (u32) 0x50u, 1, 0x80, 0x50, game_text_decode_string(2), 1);
    mgr = game_camera_get();
    func_020a99bc(mgr, 0);

    pos.x = 0;
    pos.y = 0;
    pos.z = 0xf700;
    pp = &pos;
    if (vec_ne(DS_PTR(Vec3, mgr + (u32) 0x28u), pp)) {
        vec_set(DS_PTR(Vec3, mgr + (u32) 0x28u), pp);
        DS_FIELD_W(u8, mgr, 0x49u, 1u);
    }

    zero->x = 0;
    zero->y = 0;
    zero->z = 0;
    func_020a019c(mgr, zero_va);
    scale = 0x1000;
    game_camera_update(mgr, scale, DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2au));
    color = 0x199;
    func_020ad13c(out_va, mgr + (u32) 0x4cu, color);
    DS_FIELD_W(u32, self, 0x34u, (u32) *out);

    hwptr = (ds_ptr) func_020a9888((s32) mgr);
    hwcur = DS_FIELD_R(u16, hwptr, 0u);
    hwnext = 0x26b5u;
    DS_FIELD_W(u16, self, 0x82u, hwcur);
    func_020a9890(mgr, hwnext);

    obj = func_0205e80c(0x1bcu, 0u, 4);
    if (obj != 0u) {
        cfg->f24 = 0;
        cfg->f28 = 0;
        cfg->f2c = 0;
        cfg->f30 = 0x1000;
        cfg->f34 = 0x1000;
        cfg->f38 = 0x1000;
        cfg->f3c = 0;
        cfg->f3e = 0;
        cfg->f40 = 0;
        cfg->f44 = 1;
        cfg->f45 = 1;
        obj = func_0200ff50(obj, 4, 0x265, 0, (s32) cfg_va);
    }
    DS_FIELD_W(ds_ptr, self, 0x28u, obj);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
    DS_FIELD_W(u32, self, 0x18u, 0x3cu);
    DS_FIELD_W(u16, self, 0x84u, 1u);
    func_020b90e4(0xau, 0xffu);
    ds_stack_restore(mark);
}
