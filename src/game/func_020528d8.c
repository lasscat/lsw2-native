/* Converted from lsw2-cpp (func_020528d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;
typedef struct {
    u8 d[0x48];} Tpl;
typedef struct {
    u8 pad[8];
    u32 flags;} Obj;

ds_ptr func_020528d8(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr t_va;
    ds_ptr pos_va;
    ds_ptr p_va;
    ds_ptr v_va;
    ds_ptr obj_va;
    Tpl *t;
    Vec *pos;
    u16 *p;
    s32 *v;
    Obj *obj;
    s32 ok   = 0;
    u32 kind = DS_FIELD_R(u8, arg0, 0xC);
    s32 vz;
    s32 vy;
    s32 vx;
    u16 w;
    if (kind == 100) {
        if (func_0208c7e8(DS_ADDR(data_02104dc4)) != 0) {
            ok = 1;
        }
    } else {
        if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), kind) != 0) {
            ok = 1;
        }
    }
    if (!ok) {
        return 0;
    }

    /* The four ARM local buffers (sp+0x20 t, +0x14 pos, +0 p, +8 v) live in
     * the DS scratch stack; their ds_ptr values are passed to the DS calls. */
    mark   = ds_stack_mark();
    p_va   = ds_stack_alloc(sizeof(u16) * 3u);
    v_va   = ds_stack_alloc(sizeof(s32) * 3u);
    pos_va = ds_stack_alloc(sizeof(Vec));
    t_va   = ds_stack_alloc(sizeof(Tpl));
    p      = DS_PTR(u16, p_va);
    v      = DS_PTR(s32, v_va);
    pos    = DS_PTR(Vec, pos_va);
    t      = DS_PTR(Tpl, t_va);

    vz    = DS_FIELD_R(s16, arg0, 4) << 12;
    vy    = DS_FIELD_R(s16, arg0, 2) << 12;
    vx    = DS_FIELD_R(s16, arg0, 0) << 12;
    pos->x = vx;
    pos->y = vy;
    pos->z = vz;
    w     = (u16) ((DS_FIELD_R(u16, arg0, 0xA) << 16) / 360);
    p[0]  = 0;
    p[1]  = w;
    p[2]  = 0;
    v[0]  = 0x1000;
    v[1]  = 0x1000;
    v[2]  = 0x1000;
    func_020accac(ds_host_to_va(t), pos_va, p_va, v_va);
    obj_va = func_02015138(DS_FIELD_R(u16, arg0, 8), 0, ds_host_to_va(t));
    obj = DS_PTR(Obj, obj_va);
    obj->flags &= 0xfffdfedfu;
    ds_stack_restore(mark);
    return obj_va;
}
