/* Converted from lsw2-cpp (func_0208a60c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    Vec3 pos;
    s32 id;
    u8 key0;
    u8 key1;
    u8 mode;
    u8 arg;
    u32 pad;} Entry;

typedef struct Obj Obj;
typedef struct {
    u8 pad_00[0x58];
    void (*method58)(Obj *, u8);} VTable;

typedef struct Obj {
    ds_ptr vtbl;
    u8 pad_04[8];
    u16 type;
    u8 pad_0e[0xb0 - 0xe];
    Vec3 pos;
    u8 pad_bc[0xd1 - 0xbc];
    u8 dirty;
    u8 pad_d2[0x1b4 - 0xd2];
    s32 id;
    u8 pad_1b8[0x5e0 - 0x1b8];
    u8 sub[1];} Obj;

typedef void (*Method58Fn)(ds_ptr, u8);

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

enum {
    KEY0_NONE = 0xff,
};

/*
 * Applies saved entry `index` of `entries` to the object it refers to.
 * Entries with a negative id, or with no key pair (key0 == KEY0_NONE or
 * key1 == 0), are skipped. Otherwise the key pair is passed to
 * func_02067624 (which forwards key1 to func_02067838 on slot key0 of an
 * 8-byte-element table) and used to look the object up via func_02067080.
 * If found, the object's position is copied from the entry (setting the
 * byte at 0xd1 when it changed) and the entry id is stored in the object.
 * Then, for object type 4 the entry's arg byte goes to vtable slot 0x58;
 * for type 2 it goes to func_0202c498 on the object's 0x5e0 member unless
 * arg is 0xb.
 */
void func_0208a60c(ds_ptr entries, s32 index) {
    Entry *e;
    ds_ptr obj_va;
    Obj *obj;
    ds_ptr chain1;
    ds_ptr chain2;
    ds_ptr chain3;

    e = DS_PTR(Entry, (u32)entries + (u32)index * (u32)24);
    if (e->id < 0) {
        return;
    }
    if (e->key0 == KEY0_NONE || e->key1 == 0) {
        return;
    }
    chain1 = *DS_PTR(ds_ptr, DS_ADDR(data_0210930c) + 0x68u);
    chain2 = *DS_PTR(ds_ptr, chain1 + 0x38cu);
    chain3 = *DS_PTR(ds_ptr, chain2 + 4u);
    func_02067624(chain3 + 0x28u, e->key0, e->key1);
    obj_va = (ds_ptr)func_02067080(chain2, e->key0, e->key1);
    if (obj_va == 0u) {
        return;
    }
    obj = DS_PTR(Obj, obj_va);
    if (vec_ne(&obj->pos, &e->pos)) {
        vec_set(&obj->pos, &e->pos);
        obj->dirty = 1;
    }
    obj->id = e->id;
    if (obj->type == 4) {
        DS_VCALL(obj_va, 0x58u, Method58Fn, obj_va, e->arg);
    } else if (obj->type == 2) {
        if (e->arg != 0xb) {
            func_0202c498((ds_ptr)((u32)obj_va + (u32)0x5e0), (s8)e->arg);
        }
    }
}
