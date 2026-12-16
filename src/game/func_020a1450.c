/* Converted from lsw2-cpp (func_020a1450) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad1[0x49 - 0x34];
    u8 f49;
    u8 pad2[0x324 - 0x4a];
    s32 f324;} Obj;

static inline int vec_ne(const Vec3 *a, ds_ptr b) {
    if (a->x != DS_FIELD_R(s32, b, 0) || a->y != DS_FIELD_R(s32, b, 4) || a->z != DS_FIELD_R(s32, b, 8)) {
        return 1;
    }
    return 0;
}

/* Runs func_02092eb0 on DS_ADDR(data_0210930c) twice: first with (0, 0xC000, 0), then with
 * pos - off where y is zero. Puts the y difference back afterwards. If the result
 * differs from obj->pos, copies it there and sets f49. Last, passes the point
 * with f324 added to y to func_020a019c. */
void func_020a1450(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr mark;
    ds_ptr off;
    ds_ptr v;
    ds_ptr np;
    Vec3 d;
    s32 z, x, y;
    s32 dy;
    s32 vy;

    mark = ds_stack_mark();
    off = ds_stack_alloc(12);
    v = ds_stack_alloc(12);
    np = ds_stack_alloc(12);

    DS_FIELD_W(s32, off, 0, 0);
    DS_FIELD_W(s32, off, 4, 0);
    DS_FIELD_W(s32, off, 8, 0);
    func_020aa794(obj_va, off);
    DS_FIELD_W(s32, v, 0, 0);
    DS_FIELD_W(s32, v, 4, 0xC000);
    DS_FIELD_W(s32, v, 8, 0);
    game_physics_move_with_collision(DS_ADDR(data_0210930c), off, v);

    z  = obj->pos.z - DS_FIELD_R(s32, off, 8);
    y  = DS_FIELD_R(s32, off, 4);
    x  = obj->pos.x - DS_FIELD_R(s32, off, 0);
    y -= DS_FIELD_R(s32, off, 4);
    d.y = y;
    d.x = x;
    d.z = z;
    dy  = obj->pos.y - DS_FIELD_R(s32, off, 4);

    DS_FIELD_W(s32, v, 0, d.x);
    DS_FIELD_W(s32, v, 4, d.y);
    DS_FIELD_W(s32, v, 8, d.z);
    vy = DS_FIELD_R(s32, v, 4);
    DS_FIELD_W(s32, v, 4, 0);
    game_physics_move_with_collision(DS_ADDR(data_0210930c), off, v);

    DS_FIELD_W(s32, off, 4, DS_FIELD_R(s32, off, 4) + vy + dy);
    if (vec_ne(&obj->pos, off)) {
        obj->pos.x = DS_FIELD_R(s32, off, 0);
        obj->pos.y = DS_FIELD_R(s32, off, 4);
        obj->pos.z = DS_FIELD_R(s32, off, 8);
        obj->f49 = 1;
    }
    func_020aa794(obj_va, off);

    DS_FIELD_W(s32, np, 0, DS_FIELD_R(s32, off, 0));
    DS_FIELD_W(s32, np, 4, DS_FIELD_R(s32, off, 4));
    DS_FIELD_W(s32, np, 8, DS_FIELD_R(s32, off, 8));
    DS_FIELD_W(s32, np, 4, DS_FIELD_R(s32, np, 4) + obj->f324);
    func_020a019c(obj_va, np);
    ds_stack_restore(mark);
}
