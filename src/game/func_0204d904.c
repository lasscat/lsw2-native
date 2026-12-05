/* Converted from lsw2-cpp (func_0204d904) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 pad0;
    Vec3 pos;
    u8 pad10[0x18];
    s32 halfX;
    s32 halfY;
    s32 halfZ;
    u16 angle;
} Box;

typedef struct {
    s32 pad0;
    Vec3 pos;
    u8 pad10[0x18];
    s32 halfHeight;
    s32 radius;
} Cyl;

static inline s16 sin_idx(int idx) {
    return DS_PTR(s16, DS_ADDR(data_020f88c4))[idx * 2];
}

static inline s16 cos_idx(int idx) {
    return DS_PTR(s16, DS_ADDR(data_020f88c4))[idx * 2 + 1];
}

s32 func_0204d904(ds_ptr a_va, ds_ptr b_va) {
    Box *a = (a_va != 0u) ? DS_PTR(Box, a_va) : NULL;
    Cyl *b = (b_va != 0u) ? DS_PTR(Cyl, b_va) : NULL;
    ds_ptr sp_mark;
    ds_ptr out_va;
    s32 s;
    s32 c;
    s32 x;
    s32 z;
    s32 nx;
    s32 t;
    s64 p;
    Vec3 r;

    sp_mark = ds_stack_mark();
    out_va = ds_stack_alloc(4u);

    s32 top = a->pos.y + a->halfY;
    func_0204d2b8(out_va, b_va);
    if (*DS_PTR(s32, out_va) <= top) {
        s32 bot = a->pos.y - a->halfY;
        func_0204d2a4(out_va, b_va);
        if (*DS_PTR(s32, out_va) >= bot) {
            ds_stack_restore(sp_mark);
            goto cont;
        }
    }
    ds_stack_restore(sp_mark);
    return 0;
cont:
    z = b->pos.z - a->pos.z;
    x = b->pos.x - a->pos.x;
    s = sin_idx((s32)((u16)(-(s32)a->angle)) >> 4);
    c = cos_idx((s32)((u16)(-(s32)a->angle)) >> 4);
    t = (s32) (((s64) z * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    r.x = nx;
    p = (s64) x * s;
    p = (p + 0x800) >> 12;
    t = (s32) p;
    t = (s32) (((s64) z * c + 0x800) >> 12) - t;
    r.z = t;
    s32 limX = a->halfX + b->radius;
    s32 limZ = a->halfZ + b->radius;
    return r.x <= limX && r.x >= -limX && r.z <= limZ && r.z >= -limZ;
}
