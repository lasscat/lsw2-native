/* Converted from lsw2-cpp (func_02044bac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} Word;

typedef struct {
    u8 pad0[0x1C];
    ds_ptr cur;
    u8 pad20[4];
    ds_ptr tbl;} Sub;
typedef struct {
    u8 pad0[0x5E0];
    Sub sub;} Obj;

void func_02044bac(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr c_va;   /* ARM sp+8, func_0202cbd4 out */
    ds_ptr d_va;   /* ARM sp+4, func_0202cbf4 out */
    ds_ptr e_va;   /* ARM sp+0, func_0202cbf4 out */
    ds_ptr p;
    ds_ptr q;
    ds_ptr o;
    ds_ptr tbl;
    s32 result = 0;
    s32 flag   = 0;
    s32 a, b, c, d, e, thr, big, type, t;

    mark = ds_stack_mark();
    c_va = ds_stack_alloc(4);
    d_va = ds_stack_alloc(4);
    e_va = ds_stack_alloc(4);

    p = DS_FIELD_R(ds_ptr, arg0, 4);
    if (DS_FIELD_R(u8, p, 0x698) != 0) {
        if (func_0201eec4((ds_ptr)((u32)p + 0xb0), (ds_ptr)((u32)arg0 + 0x18), 0x8000) != 0) {
            flag = 1;
        }
    }
    if (flag != 0) {
        result = 1;
    } else {
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        if (DS_FIELD_R(u8, p, 0x696) == 0) {
            result = 1;
        } else if (DS_FIELD_R(u8, arg0, 0x24) != 0 && DS_FIELD_R(s32, p, 0x5fc) != 0) {
            if (func_0202cb44((ds_ptr)((u32)p + 0x5e0)) != 0) {
                o    = DS_FIELD_R(ds_ptr, arg0, 4);
                q    = DS_FIELD_R(ds_ptr, o, 0x5fc);
                tbl  = DS_FIELD_R(ds_ptr, o, 0x604);
                a    = 0;
                thr  = DS_FIELD_R(s32, tbl, 8);
                type = DS_FIELD_R(u8, q, 9);
                if ((u32)(type - 4) <= 0x10 && ((1u << (u32)(type - 4)) & 0x18001u) != 0) {
                    a = 1;
                }
                b = (DS_FIELD_R(u8, q, 8) == 4);
                func_0202cbd4(c_va, q);
                c = DS_FIELD_R(s32, c_va, 0);
                if (thr <= c) {
                    if (a != 0) {
                        result = 1;
                    }
                }
                if (result == 0 && b == 0) {
                    p = DS_FIELD_R(ds_ptr, arg0, 4);
                    func_0202cbf4(d_va, DS_FIELD_R(ds_ptr, p, 0x5fc));
                    d   = DS_FIELD_R(s32, d_va, 0);
                    big = thr < d;
                    t   = func_0202c59c((ds_ptr)((u32)p + 0x5e0),
                                        (s32)((u32)arg0 + 0x10), (s32)((u32)arg0 + 0x14));
                    if (big) {
                        if (t != 0) {
                            if (a != 0) {
                                result = 1;
                            }
                        } else if (a != 0) {
                            func_0202cbf4(e_va, DS_FIELD_R(ds_ptr, p, 0x5fc));
                            e = DS_FIELD_R(s32, e_va, 0);
                            if (FX_Div(e, 0x2000) - thr > 0) {
                                result = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (result != 0) {
        if (DS_FIELD_R(u8, arg0, 0x25) != 0) {
            ds_ptr src = DS_FIELD_R(ds_ptr,
                                    DS_FIELD_R(ds_ptr,
                                               DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68),
                                               0x38c), 4);
            func_020675d8((ds_ptr)((u32)src + 0x28), DS_FIELD_R(u8, arg0, 0x25));
        }
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        DS_FIELD_W(u32, p, 8, DS_FIELD_R(u32, p, 8) | 0x200u);
        {
            ds_ptr dst_va = (ds_ptr)((u32)p + 0x60);
            ds_ptr src_va = DS_ADDR(data_020ff9b4);

            if (dst_va != src_va) {
                DS_FIELD_W(s32, dst_va, 0, DS_FIELD_R(s32, src_va, 0));
                DS_FIELD_W(s32, dst_va, 4, DS_FIELD_R(s32, src_va, 4));
                DS_FIELD_W(s32, dst_va, 8, DS_FIELD_R(s32, src_va, 8));
            }
        }
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        func_02004b68(p, 1, p, 2);
        DS_FIELD_W(u8, arg0, 0xc, (u8)(DS_FIELD_R(u8, arg0, 0xc) | 1u));
    } else {
        p = DS_FIELD_R(ds_ptr, arg0, 4);
        func_0204a62c((ds_ptr)((u32)p + 0x5ce), p);
    }
    ds_stack_restore(mark);
}
