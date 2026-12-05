/* Converted from lsw2-cpp (func_020202bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020202bc (516 bytes).
 * Creates the child entity for this object and copies a position into it.
 */
typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u8 pre[0x24];
    Vec pos;
    s32 s[3];
    u16 w[4];
    u8 f[2];} Tpl;

typedef struct {
    u8 pre[0x8c];
    Tpl tpl;
    u8 mid[0xea];
    u16 f1be;} Ent;

typedef struct {
    u8 pre[4];
    Vec pos;} Par;

typedef struct {
    u8 pre[0x3c];
    ds_ptr parent;
    u8 pre2[0x4c];
    Tpl tpl;
    u8 mid[0x13e];
    u16 type;
    u8 mid2[0x10];
    ds_ptr child;} Obj;

enum {
    CHILD_POS_OFF = 0xb0,  /* ARM [r2, #0xb0]: Ent/Ent.tpl.pos */
    CHILD_FLAG_OFF = 0xd1, /* ARM [r2, #0xd1]: Ent.tpl.f[1] */
    CHILD_F1BE_OFF = 0x1be,/* ARM child + 0x100 + 0xbe */
    PAR_POS_OFF   = 0x4,   /* ARM [r3, #0x4]: Par.pos */
    OBJ_POS_OFF   = 0xb0,  /* ARM r4 + 0xb0: Obj.tpl.pos */
};

void func_020202bc(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr mark;
    ds_ptr t_va;   /* func_020accac out Tpl / func_02015138 template */
    ds_ptr p_va;   /* u16 p[4] */
    ds_ptr v_va;   /* s32 v[3] */
    ds_ptr child;
    ds_ptr par;
    u16 type = obj->type;
    u32 var;

    /* func_020accac and func_02015138 take DS addresses of these local buffers. */
    mark = ds_stack_mark();
    t_va = ds_stack_alloc((u32)sizeof(Tpl));
    p_va = ds_stack_alloc(8u); /* four u16 p[] entries, byte offsets 0/2/4 */
    v_va = ds_stack_alloc((u32)(sizeof(s32) * 3));

    if (type == 0x182) {
        DS_FIELD_W(s32, v_va, 0, 0x1000);
        DS_FIELD_W(s32, v_va, 4, 0x1000);
        DS_FIELD_W(s32, v_va, 8, 0x1000);
        DS_FIELD_W(u16, p_va, 0, 0);
        DS_FIELD_W(u16, p_va, 2, obj->tpl.w[1]);
        DS_FIELD_W(u16, p_va, 4, 0);
        func_020accac(t_va, (ds_ptr)((u32)obj_va + OBJ_POS_OFF), p_va, v_va);
        obj->child = func_02015138(0x198, 0, t_va);
    } else if (type == 0x57) {
        DS_FIELD_W(s32, v_va, 0, 0x1000);
        DS_FIELD_W(s32, v_va, 4, 0x1000);
        DS_FIELD_W(s32, v_va, 8, 0x1000);
        DS_FIELD_W(u16, p_va, 0, 0);
        DS_FIELD_W(u16, p_va, 2, obj->tpl.w[1]);
        DS_FIELD_W(u16, p_va, 4, 0);
        func_020accac(t_va, (ds_ptr)((u32)obj_va + OBJ_POS_OFF), p_va, v_va);
        obj->child = func_02015138(0x19f, 0, t_va);
    } else {
        DS_FIELD_W(s32, v_va, 0, 0x1000);
        DS_FIELD_W(s32, v_va, 4, 0x1000);
        DS_FIELD_W(s32, v_va, 8, 0x1000);
        DS_FIELD_W(u16, p_va, 0, 0);
        DS_FIELD_W(u16, p_va, 2, obj->tpl.w[1]);
        DS_FIELD_W(u16, p_va, 4, 0);
        func_020accac(t_va, (ds_ptr)((u32)obj_va + OBJ_POS_OFF), p_va, v_va);
        obj->child = func_02015138(0x197, 0, t_va);
    }

    var = (obj->parent != 0);
    if (var != 0) {
        child = obj->child;
        par   = obj->parent;
        if (DS_FIELD_R(s32, child, CHILD_POS_OFF + 0) != DS_FIELD_R(s32, par, PAR_POS_OFF + 0) ||
            DS_FIELD_R(s32, child, CHILD_POS_OFF + 4) != DS_FIELD_R(s32, par, PAR_POS_OFF + 4) ||
            DS_FIELD_R(s32, child, CHILD_POS_OFF + 8) != DS_FIELD_R(s32, par, PAR_POS_OFF + 8)) {
            var = 1;
        } else {
            var = 0;
        }
        if (var != 0) {
            if ((ds_ptr)((u32)child + CHILD_POS_OFF) != (ds_ptr)((u32)par + PAR_POS_OFF)) {
                DS_FIELD_W(s32, child, CHILD_POS_OFF + 0, DS_FIELD_R(s32, par, PAR_POS_OFF + 0));
                DS_FIELD_W(s32, child, CHILD_POS_OFF + 4, DS_FIELD_R(s32, par, PAR_POS_OFF + 4));
                DS_FIELD_W(s32, child, CHILD_POS_OFF + 8, DS_FIELD_R(s32, par, PAR_POS_OFF + 8));
            }
            DS_FIELD_W(u8, child, CHILD_FLAG_OFF, 1);
        }
    } else {
        Vec *own = &obj->tpl.pos;

        child = obj->child;
        if (DS_FIELD_R(s32, child, CHILD_POS_OFF + 0) != own->x ||
            DS_FIELD_R(s32, child, CHILD_POS_OFF + 4) != own->y ||
            DS_FIELD_R(s32, child, CHILD_POS_OFF + 8) != own->z) {
            var = 1;
        } else {
            var = 0;
        }
        if (var != 0) {
            if ((ds_ptr)((u32)child + CHILD_POS_OFF) != (ds_ptr)((u32)obj_va + OBJ_POS_OFF)) {
                DS_FIELD_W(s32, child, CHILD_POS_OFF + 0, own->x);
                DS_FIELD_W(s32, child, CHILD_POS_OFF + 4, own->y);
                DS_FIELD_W(s32, child, CHILD_POS_OFF + 8, own->z);
            }
            DS_FIELD_W(u8, child, CHILD_FLAG_OFF, 1);
        }
    }
    DS_FIELD_W(u16, obj->child, CHILD_F1BE_OFF, 0);
    ds_stack_restore(mark);
}
