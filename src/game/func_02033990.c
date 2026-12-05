/* Converted from lsw2-cpp (func_02033990) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02033990(ds_ptr self_va) {
    ds_ptr stack_mark;
    ds_ptr frame;
    ds_ptr c_va;
    ds_ptr a_va;
    ds_ptr b_va;
    ds_ptr dist_va;
    ds_ptr self_obj;
    ds_ptr src;
    ds_ptr list;
    ds_ptr l;
    ds_ptr dst;
    s32 idx;
    s32 q;
    s32 radius;
    s32 ok;

    stack_mark = ds_stack_mark();
    frame = ds_stack_alloc(0x14);
    c_va = frame;
    a_va = (ds_ptr) ((u32) frame + 4u);
    b_va = (ds_ptr) ((u32) frame + 8u);
    dist_va = (ds_ptr) ((u32) frame + 0x0cu);

    self_obj = DS_FIELD_R(ds_ptr, self_va, 4);
    src = (ds_ptr) ((u32) self_obj + 0xb0u);
    list = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu);
    idx = (s32) func_02093534((s32) DS_ADDR(data_0210930c), (s32) self_obj);

    if (DS_FIELD_R(u8, self_obj, 0x40u) != 0) {
        ok = 0;
        if (DS_FIELD_R(u8, self_obj, 0x41u) != 0) {
            l = DS_FIELD_R(ds_ptr, self_obj, 0x54u);
            if (l != 0u) {
                l = (ds_ptr) ((u32) l - 4u);
            }
            if (l != 0u) {
                ok = 1;
            }
        }
        if (ok == 0) {
            dst = (ds_ptr) ((u32) self_obj + 0x6a0u);
            if (dst != src) {
                DS_FIELD_W(s32, dst, 0, DS_FIELD_R(s32, src, 0));
                DS_FIELD_W(s32, dst, 4, DS_FIELD_R(s32, src, 4));
                DS_FIELD_W(s32, dst, 8, DS_FIELD_R(s32, src, 8));
            }
        }
    }

    func_02007f24(a_va, 12.0);
    q = (s32) (((s64) DS_FIELD_R(s32, a_va, 0) * (s64) (s32) ((u32) idx << 12) + 0x800) >> 12);
    func_02007f24(b_va, 4.0);
    DS_FIELD_W(s32, dist_va, 0, 0);
    radius = DS_FIELD_R(s32, b_va, 0) + q;
    func_0200f5d0(src, (ds_ptr) ((u32) list + 0xb0u), radius, dist_va);
    func_02007f24(c_va, 2.0);
    ds_stack_restore(stack_mark);
}
