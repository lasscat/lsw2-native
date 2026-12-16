/* Converted from lsw2-cpp (func_02005854) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Holder {
    u8 pad00[4];
    Vec3 pos;
} Holder;

/* Field offsets mirror the frozen ARM displacements off r7 (the object). */
typedef struct Obj {
    ds_ptr vtable;      /* +0x00 */
    u8 pad04[0x2c];
    ds_ptr f30;         /* +0x30 */
    u8 pad34[0x58];
    u8 f8c[0x24];       /* +0x8c */
    Vec3 fb0;           /* +0xb0 */
    u8 padbc[0xc];
    u16 fc8;            /* +0xc8 */
    u16 fca;            /* +0xca */
    u8 padcc[4];
    u8 fd0;             /* +0xd0 */
    u8 fd1;             /* +0xd1 */
    u8 padd2[0x5da - 0xd2];
    u8 f5da;            /* +0x5da */
    u8 pad5db[0x6bb - 0x5db];
    u8 f6bb;            /* +0x6bb */
} Obj;

static void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static void vec_xyz(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Rotates (x, z) of v about the Y axis by a using the 16-bit sin/cos table, 20.12 rounding. */
static void vec_roty(Vec3 *v, u16 a) {
    s32 s = (s32) DS_PTR(s16, DS_ADDR(data_020f88c4))[(a >> 4) * 2];
    s32 c = (s32) DS_PTR(s16, DS_ADDR(data_020f88c4))[(a >> 4) * 2 + 1];
    s32 x = v->x;
    s32 z = v->z;
    s32 nx;
    s32 t;
    t  = (s32) (((s64) z * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    v->x = nx;
    t    = (s32) (((s64) x * s + 0x800) >> 12);
    t    = (s32) (((s64) z * c + 0x800) >> 12) - t;
    v->z = t;
}

static void place_offset(ds_ptr obj, ds_ptr pos_va, f64 side) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr fwd_va = ds_stack_alloc((u32) sizeof(s32));
    ds_ptr lat_va = ds_stack_alloc((u32) sizeof(s32));
    Vec3 v;
    Vec3 *pos = DS_PTR(Vec3, pos_va);
    s32 fwd;
    s32 lat;
    func_02007f24(fwd_va, 0.5);
    func_02007f24(lat_va, side);
    fwd = DS_FIELD_R(s32, fwd_va, 0);
    lat = DS_FIELD_R(s32, lat_va, 0);
    vec_xyz(&v, lat, 0x5000, fwd);
    {
        const Vec3 *sv = &v;
        if (pos != sv) {
            pos->x = sv->x;
            pos->y = sv->y;
            pos->z = sv->z;
        }
    }
    vec_roty(pos, DS_FIELD_R(u16, obj, 0xca));
    pos->x += DS_FIELD_R(s32, obj, 0xb0);
    pos->y += DS_FIELD_R(s32, obj, 0xb4);
    pos->z += DS_FIELD_R(s32, obj, 0xb8);
    ds_stack_restore(mark);
}

static void add_local_offset(ds_ptr obj, ds_ptr pos_va, ds_ptr off_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr tmp_va = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 *pos = DS_PTR(Vec3, pos_va);
    if (DS_FIELD_R(u8, obj, 0xd0) != 0) {
        DS_FIELD_W(u8, obj, 0xd1, 1);
        DS_FIELD_W(u8, obj, 0xd0, 0);
        func_01ffa6f8(obj + 0x8cu, obj + 0xc8u);
    }
    func_01ffa958(tmp_va, obj + 0x8cu, off_va);
    pos->x += DS_FIELD_R(s32, tmp_va, 0);
    pos->y += DS_FIELD_R(s32, tmp_va, 4);
    pos->z += DS_FIELD_R(s32, tmp_va, 8);
    ds_stack_restore(mark);
}

ds_ptr func_02005854(ds_ptr obj, u8 arg1, s32 arg2, s32 mode, s32 arg4) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr pos_va = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr off_va = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 *pos = DS_PTR(Vec3, pos_va);
    Vec3 *off = DS_PTR(Vec3, off_va);
    s32 placed = 0;
    ds_ptr result;
    s32 r;
    u8 kind;

    pos->x = 0;
    pos->y = 0;
    pos->z = 0;
    kind = DS_FIELD_R(u8, obj, 0x6bb);
    if ((kind >= 0x54 && kind <= 0x63) || (u32) (kind - 0x35) <= 1) {
        ds_ptr h = DS_FIELD_R(ds_ptr, obj, 0x30);
        if (h != 0) {
            vec_set(pos, DS_PTR(Vec3, h + 4));
        } else {
            vec_set(pos, DS_PTR(Vec3, obj + 0xb0u));
        }
    } else if (func_02093fd0(game_world_get_level_id(DS_ADDR(data_0210930c))) == 0x11) {
        switch (mode) {
            case 4:
                place_offset(obj, pos_va, 1.25);
                break;
            case 5:
            default:
                place_offset(obj, pos_va, -1.25);
                break;
        }
    } else {
        func_0200c6d4(obj, mode, pos_va);
        placed = 1;
    }
    off->x = 0;
    off->y = 0xccc;
    off->z = 0x1000;
    add_local_offset(obj, pos_va, off_va);
    r = DS_VCALL(obj, 0x44u, s32 (*)(ds_ptr), obj);
    result = func_02010c6c(obj, (s32) arg1, arg2, r, DS_FIELD_R(u8, obj, 0x5da),
                           pos_va, arg4, (u8) (placed == 0));
    if (result != 0) {
        func_020192d8(result, obj + 0xb0u);
    }
    ds_stack_restore(mark);
    return result;
}
