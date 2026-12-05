/* Converted from lsw2-cpp (func_0204fa60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0204fa60: computes a Big result for self/obj and copies its vector out.
 *
 * All DS-resident objects and the frame-local Big/Place/Msg/Z blocks are
 * addressed with ds_ptr. The frame base mirrors ARM sp+0x000; the result block
 * is sp+0x0e0 and its f word is sp+0x104. Every direct call is issued with its
 * arguments already evaluated into temporaries so the ARM bl order is exact.
 * The clear/copy loops are inlined (no new helper functions).
 */
typedef void (*ObjFn)(ds_ptr, ds_ptr);

typedef struct {
    s32 v;
    s32 pad[3];
} Row;

enum {
    TAG_OBJ = 0x80000000
};

/* Helper name already present in the frozen baseline. */
static inline s32 has_link(ds_ptr obj) {
    s32 flag = 0;
    ds_ptr p;

    if (DS_FIELD_R(u8, obj, 0x40) != 0 && DS_FIELD_R(u8, obj, 0x41) != 0) {
        p = DS_FIELD_R(ds_ptr, obj, 0x54);
        if (p != 0) {
            p = (ds_ptr)((u32)p - 4u);
        }
        if (p != 0) {
            flag = 1;
        }
    }
    return flag;
}

void func_0204fa60(ds_ptr self_va, ds_ptr obj_va, ds_ptr dir_va, ds_ptr arg3, ds_ptr out) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr res;
    ds_ptr pos;
    ds_ptr tmp;
    ds_ptr z;
    ds_ptr msg;
    ds_ptr m2;
    ds_ptr f;
    ds_ptr f20;
    u8 i;
    u32 k;
    s32 t0;
    s32 t1;
    s32 t2;
    s32 t3;

    mark  = ds_stack_mark();
    frame = ds_stack_alloc(336);                 /* ARM sp+0x000 .. sp+0x150 */
    res   = (ds_ptr)((u32)frame + 224u);         /* 0x0e0: 10 words */
    pos   = (ds_ptr)((u32)frame + 200u);         /* 0x0c8:  6 words */
    tmp   = (ds_ptr)((u32)frame + 160u);         /* 0x0a0: 10 words */
    z     = (ds_ptr)((u32)frame + 264u);         /* 0x108: 18 words */
    msg   = (ds_ptr)((u32)frame + 32u);          /* 0x020:  2 words */
    m2    = (ds_ptr)((u32)frame + 24u);          /* 0x018:  2 words */

    /* inlined big_clear: res.a/b/c/d/e/f = 0 (10 words at 0x00..0x24) */
    for (k = 0; k < 10; k++) {
        DS_FIELD_W(s32, res, (u32)k * 4u, 0);
    }

    if (DS_FIELD_R(u8, self_va, 0) == 0) {
        i = DS_FIELD_R(u8, self_va, 2);
        t0 = DS_PTR(Row, DS_ADDR(data_020ff824))[i].v;
        t1 = DS_PTR(Row, DS_ADDR(data_020ff820))[i].v;
        t2 = DS_PTR(Row, DS_ADDR(data_020ff82c))[i].v;
        func_0204ff60(tmp, self_va, obj_va, dir_va, arg3, t0, t1, t2);
        /* inlined big_copy: res = tmp (10 words) */
        for (k = 0; k < 10; k++) {
            DS_FIELD_W(s32, res, (u32)k * 4u, DS_FIELD_R(s32, tmp, (u32)k * 4u));
        }
    } else {
        f20 = DS_FIELD_R(ds_ptr, obj_va, 0x20);
        func_0204c5fc(pos, (s32)((u32)f20 + 4u), (s32)((u32)f20 + 0x14u));
        if ((DS_FIELD_R(s32, dir_va, 0) != 0 || DS_FIELD_R(s32, dir_va, 4) != 0 ||
             DS_FIELD_R(s32, dir_va, 8) != 0) || has_link(obj_va)) {
            if ((DS_FIELD_R(u32, obj_va, 8) & 0x100u) == 0x100u) {
                i = DS_FIELD_R(u8, self_va, 2);
                if ((DS_FIELD_R(u32, obj_va, 8) & 0x80u) == 0x80u) {
                    t0 = DS_PTR(Row, DS_ADDR(data_020ff824))[i].v;
                    t1 = DS_PTR(Row, DS_ADDR(data_020ff820))[i].v;
                    t2 = DS_PTR(Row, DS_ADDR(data_020ff828))[i].v;
                    t3 = DS_PTR(Row, DS_ADDR(data_020ff82c))[i].v;
                    func_0204ec14(tmp, obj_va, pos, dir_va, arg3,
                                  (ds_ptr)((u32)self_va + 4u), t0, t1, t2, t3);
                } else {
                    t0 = DS_PTR(Row, DS_ADDR(data_020ff824))[i].v;
                    t1 = DS_PTR(Row, DS_ADDR(data_020ff820))[i].v;
                    t2 = DS_PTR(Row, DS_ADDR(data_020ff828))[i].v;
                    t3 = DS_PTR(Row, DS_ADDR(data_020ff82c))[i].v;
                    func_0204f014(tmp, obj_va, (s32)pos, (s32)dir_va, (s32)arg3,
                                  (s32)((u32)self_va + 4u), t0, t1, t2, t3);
                }
                /* inlined big_copy */
                for (k = 0; k < 10; k++) {
                    DS_FIELD_W(s32, res, (u32)k * 4u, DS_FIELD_R(s32, tmp, (u32)k * 4u));
                }
            }
        } else {
            /* inlined zero of the 18-word Z scratch block */
            for (k = 0; k < 18; k++) {
                DS_FIELD_W(s32, z, (u32)k * 4u, 0);
            }
            i = DS_FIELD_R(u8, self_va, 2);
            t0 = DS_PTR(Row, DS_ADDR(data_020ff824))[i].v;
            t1 = DS_PTR(Row, DS_ADDR(data_020ff820))[i].v;
            t2 = DS_PTR(Row, DS_ADDR(data_020ff82c))[i].v;
            func_0204e66c(tmp, obj_va, pos, arg3, t0, t1, t2, z);
            /* inlined big_copy */
            for (k = 0; k < 10; k++) {
                DS_FIELD_W(s32, res, (u32)k * 4u, DS_FIELD_R(s32, tmp, (u32)k * 4u));
            }
        }
    }

    func_020502c8(self_va, res);

    if (DS_FIELD_R(s32, res, 12) != 0 || DS_FIELD_R(ds_ptr, res, 0x24u) != 0u) {
        DS_FIELD_W(ds_ptr, msg, 0, DS_FIELD_R(ds_ptr, res, 0x24u));
        DS_FIELD_W(u8, msg, 4, 0);
        if (DS_FIELD_R(ds_ptr, msg, 0) == 0u &&
            DS_FIELD_R(s32, res, 12) != DS_FIELD_R(s32, res, 16)) {
            DS_FIELD_W(u8, msg, 4, 2);
        }
        /* ARM 0x460: ldr r2,[r7,#16] / blx r2 -> direct pointer field 0x10 */
        DS_ICALL(DS_FIELD_R(ds_ptr, obj_va, 0x10), ObjFn, obj_va, msg);

        /* ARM 0x47c: f = res.f (sp+0x104); msg.who = obj_va; ldr r2,[r0,#16] / blx r2 */
        f = DS_FIELD_R(ds_ptr, res, 0x24u);
        if (f != 0u) {
            DS_FIELD_W(ds_ptr, msg, 0, obj_va);
            DS_ICALL(DS_FIELD_R(ds_ptr, f, 0x10), ObjFn, f, msg);
        }
    }

    if ((DS_FIELD_R(u32, res, 16) & (u32)TAG_OBJ) != 0u) {
        ds_ptr o = (ds_ptr)(DS_FIELD_R(u32, res, 16) & ~(u32)TAG_OBJ);

        DS_FIELD_W(u8, m2, 4, 1);
        DS_FIELD_W(ds_ptr, m2, 0, o);
        /* ARM 0x4a8: ldr r2,[r7,#16] / blx r2 */
        DS_ICALL(DS_FIELD_R(ds_ptr, obj_va, 0x10), ObjFn, obj_va, m2);
        DS_FIELD_W(ds_ptr, m2, 0, obj_va);
        /* ARM 0x4bc: ldr r2,[r5,#16] / blx r2 */
        DS_ICALL(DS_FIELD_R(ds_ptr, o, 0x10), ObjFn, o, m2);
    }

    DS_FIELD_W(s32, out, 0, DS_FIELD_R(s32, res, 0));
    DS_FIELD_W(s32, out, 4, DS_FIELD_R(s32, res, 4));
    DS_FIELD_W(s32, out, 8, DS_FIELD_R(s32, res, 8));
    ds_stack_restore(mark);
}
