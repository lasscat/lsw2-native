/* Converted from lsw2-cpp (func_0206dad0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} Half;

typedef struct {
    Half x;
    Half y;
    Half z;} Ang3;

typedef struct {
    u8 pad0[0xB0];
    Vec3 pos;
    u8 pad1[0xC8 - 0xBC];
    Ang3 ang;
    u8 pad2[0xD0 - 0xCE];
    u8 angDirty;
    u8 posDirty;} Obj;

typedef struct {
    s16 x, y, z, w;} Src;

typedef struct {
    u8 pad0[0x1a8];
    u16 f1a8;
    u8 pad1[0x5d6 - 0x1aa];
    u8 flag;} Slot;

typedef struct {
    u8 pad[0x4c];
    ds_ptr slots[4];} Mgr;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline int half_eq(const Half *a, Half b) {
    return a->v == b.v;
}

static inline void half_set(Half *d, Half v) {
    d->v = v.v;
}

static inline void sync_pos(Obj *o, const Vec3 *p) {
    if (vec_ne(&o->pos, p)) {
        vec_set(&o->pos, p);
        o->posDirty = 1;
    }
}

static inline void sync_ang(Obj *o, const Ang3 *a) {
    int e;
    int f;
    f = 0;
    e = 0;
    if (half_eq(&a->x, o->ang.x)) {
        if (half_eq(&a->y, o->ang.y)) {
            e = 1;
        }
    }
    if (e) {
        if (half_eq(&a->z, o->ang.z)) {
            f = 1;
        }
    }
    if (!f) {
        half_set(&o->ang.x, a->x);
        half_set(&o->ang.y, a->y);
        half_set(&o->ang.z, a->z);
        o->angDirty = 1;
    }
}

/*
 * Resets state at this+0x2c/0x34/0x38, then (when this+0x44 holds a source
 * record) either copies the record's position and Y rotation onto the object picked
 * by DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a) through the dirty-flag setters sync_pos/sync_ang, or,
 * with bit 0x40 of DS_GLOBAL(s32, data_027e02a8) set, sends the record's byte 0xd and that
 * index as message id 0xf through func_020b04f0. Then flags all four slots of
 * DS_GLOBAL(Mgr, data_0210930c), saves the sub-engine backdrop colour in this+0x40 and clears
 * it to black, and sets this+0x3c to 5.
 *
 * Source coordinates are whole units shifted to 20.12 fixed point. The Y rotation
 * is 20.12 fixed-point radians: multiplying by 0x28BE60DB9391 / 2^44
 * (= 65536 / (2 * pi * 4096)) and rounding converts it to a 16-bit angle.
 */
enum {
    SUB_BG_PALETTE = 0x05000400, /* first entry = sub-engine backdrop colour */
};

void func_0206dad0(ds_ptr this) {
    Obj *o;
    Src *s;
    ds_ptr p44;
    ds_ptr sPtr;
    ds_ptr mark;
    ds_ptr buf_va;
    u8 *buf;
    u8 idx;
    ds_ptr slot;
    Vec3 pos;
    Ang3 ang;
    u32 i;
    s32 x, y, z;
    s64 rot_y;

    func_02067be4(this + 0x2c, 0, 0, 0, 0, 0, 0);
    func_020540b4(DS_ADDR(data_02101b78), 1, 4);
    DS_FIELD_W(s32, this, 0x38, func_02062a7c(0, 2));
    DS_FIELD_W(s32, this, 0x34, 0);
    func_0206e098(this);
    p44 = DS_FIELD_R(ds_ptr, this, 0x44);
    if (p44 != 0) {
        if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0) {
            func_020a3458(game_camera_get(), 1);
            idx = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a);
            o = DS_PTR(Obj, DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx << 2));
            sPtr = DS_FIELD_R(ds_ptr, p44, 0);
            s = DS_PTR(Src, sPtr);
            z = s->z << 12;
            y = s->y << 12;
            x = s->x << 12;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            sync_pos(o, &pos);
            sPtr = DS_FIELD_R(ds_ptr, p44, 0);
            s = DS_PTR(Src, sPtr);
            ang.x.v = 0;
            rot_y = (s64) s->w;
            rot_y = rot_y * 0x28BE60DB9391LL + 0x80000000000LL; /* rad -> angle, rounded */
            ang.y.v = (s32) (rot_y >> 44);
            ang.z.v = 0;
            sync_ang(o, &ang);
        } else {
            mark = ds_stack_mark();
            buf_va = ds_stack_alloc(0x1c);
            buf = DS_PTR(u8, buf_va);
            idx = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a);
            buf[1] = idx;
            sPtr = DS_FIELD_R(ds_ptr, p44, 0);
            buf[0] = DS_FIELD_R(u8, sPtr, 0xd);
            func_020b04f0(DS_ADDR(data_0210794c), 0xf, buf_va, 0xff);
            ds_stack_restore(mark);
        }
    }
    for (i = 0; i < 4; i++) {
        slot = DS_GLOBAL(Mgr, data_0210930c).slots[i];
        if (slot != 0) {
            DS_FIELD_W(u8, slot, 0x5d6, 1);
            DS_FIELD_W(u16, slot + 0x100, 0xa8,
                       (u16)(DS_FIELD_R(u16, slot + 0x100, 0xa8) | 0x10));
        }
    }
    DS_FIELD_W(s32, this, 0x40, (s32)*DS_PTR(u16, SUB_BG_PALETTE));
    *DS_PTR(u16, SUB_BG_PALETTE) = 0;
    game_audio_play_sfx(0x95, 0);
    DS_FIELD_W(s32, this, 0x3c, 5);
}
