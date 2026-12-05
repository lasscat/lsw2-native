/* Converted from lsw2-cpp (func_0208a738) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    Vec3 pos;       /* 0x00 */
    s32 id;         /* 0x0C */
    u8 key0;        /* 0x10 */
    u8 key1;        /* 0x11 */
    u8 mode;        /* 0x12 */
    u8 arg;         /* 0x13 */
    u32 pad;} Entry;

typedef struct {
    u16 first;
    s16 end;
    u8 pad4[4];
    s8 id;
    u8 active;} Zone;

typedef struct {
    Entry entries[434];
    u8 pad_28b0[0x28c4 - 0x28b0];
    Zone zones[7];} Mgr;

typedef struct {
    ds_ptr vtable;
    u8 pad_04[4];
    u32 flags;      /* 0x08 */
    u16 type;       /* 0x0C */
    u8 pad_0e[0x88 - 0xe];
    u8 key0;        /* 0x88 */
    u8 key1;        /* 0x89 */
    u8 pad_8a[0xb0 - 0x8a];
    Vec3 pos;       /* 0xb0 */
    u8 pad_bc[0xd1 - 0xbc];
    u8 dirty;       /* 0xd1 */
    u8 pad_d2[0x1b4 - 0xd2];
    s32 id;         /* 0x1b4 */
    u8 pad_1b8[0x5e0 - 0x1b8];
    u8 sub[1];      /* 0x5e0 */
} Obj;

typedef struct {
    u8 pad_00[0x4c];
    ds_ptr objs[4];} Glob;

enum {
    ZONE_SIZE      = 10,     /* sizeof(Zone) */
    ZONE_FIRST_OFS = 0x28c4, /* zones[0].first */
    ZONE_END_OFS   = 0x28c6  /* zones[0].end */
};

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

/* obj is a 32-bit DS address; every field is reached at its ARM byte offset. */
static void apply_entry(ds_ptr obj, const Entry *e) {
    Vec3 op;
    op.x = DS_FIELD_R(s32, obj, 0xb0u);
    op.y = DS_FIELD_R(s32, obj, 0xb4u);
    op.z = DS_FIELD_R(s32, obj, 0xb8u);
    if (vec_ne(&op, &e->pos)) {
        vec_set(&op, &e->pos);
        DS_FIELD_W(s32, obj, 0xb0u, op.x);
        DS_FIELD_W(s32, obj, 0xb4u, op.y);
        DS_FIELD_W(s32, obj, 0xb8u, op.z);
        DS_FIELD_W(u8, obj, 0xd1u, 1);
    }
    DS_FIELD_W(s32, obj, 0x1b4u, e->id);
    if (DS_FIELD_R(u16, obj, 0x0cu) == 4) {
        DS_VCALL(obj, 0x58u, void (*)(ds_ptr, u8), obj, e->arg);
    } else if (DS_FIELD_R(u16, obj, 0x0cu) == 2) {
        if (e->arg != 0xbu) {
            func_0202c498(obj + 0x5e0u, e->arg);
        }
    }
}

/* Called for every object on func_02089e60's two node lists. */
void func_0208a738(ds_ptr mgr_va, s32 slot, ds_ptr obj, ds_ptr seen_va) {
    u8 hit;
    u16 i;
    u8 found;
    u8 j;
    ds_ptr glob = DS_ADDR(data_0210930c);
    ds_ptr zone = (u32) mgr_va + (u32) slot * (u32) ZONE_SIZE + (u32) ZONE_FIRST_OFS;

    if (!(DS_FIELD_R(u32, obj, 0x08u) & 0x100000u)) {
        return;
    }
    found = 0;
    for (j = 0; j < 4; j++) {
        if (obj == DS_FIELD_R(ds_ptr, glob, 0x4cu + (u32) j * 4u)) {
            found = 1;
            break;
        }
    }
    if (found) {
        return;
    }
    if (DS_FIELD_R(u8, obj, 0x89u) == 0) {
        return;
    }
    hit = 0;
    for (i = DS_FIELD_R(u16, zone, 0u);
         i < DS_FIELD_R(s16, zone, 2u); i++) {
        ds_ptr entry_va = (u32) mgr_va + (u32) i * 0x18u;
        Entry *e = DS_PTR(Entry, entry_va);
        if (DS_FIELD_R(u8, entry_va, 0x11u) == 0) {
            break;
        }
        if (DS_FIELD_R(u8, obj, 0x88u) == DS_FIELD_R(u8, entry_va, 0x10u) &&
            DS_FIELD_R(u8, obj, 0x89u) == DS_FIELD_R(u8, entry_va, 0x11u)) {
            DS_FIELD_W(u8, seen_va, (u32) i, 1u);
            apply_entry(obj, e);
            hit = 1;
            break;
        }
    }
    if (hit == 0) {
        DS_FIELD_W(u32, obj, 0x08u, DS_FIELD_R(u32, obj, 0x08u) | 2u);
    }
}
