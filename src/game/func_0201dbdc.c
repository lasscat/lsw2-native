/* Converted from lsw2-cpp (func_0201dbdc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Every object/table pointer in this object graph is a 32-bit DS address.
 * Field offsets are the exact byte offsets from the ARM loads/stores; the
 * sub-object at this+0x200 is addressed as a ds_ptr rather than a host pointer.
 */

ds_ptr func_0201dbdc(ds_ptr this_va, u32 a1, u32 a2, ds_ptr a3_va) {
    ds_ptr sub_va;
    ds_ptr s_va;
    ds_ptr tab_va;
    ds_ptr p_va;
    ds_ptr t_va;
    ds_ptr q_va;
    ds_ptr result_va;
    u16 idx;
    u16 val;
    u32 w;

    func_02011384(this_va, a1, a2, (s32) a3_va);
    sub_va = (ds_ptr)((u32) this_va + 0x200u);
    DS_FIELD_W(ds_ptr, this_va, 0, DS_ADDR(data_020fd2c8));
    DS_FIELD_W(u16, sub_va, 0x20, DS_FIELD_R(u16, a3_va, 0x3E));
    DS_FIELD_W(u16, sub_va, 0x22, 0);
    DS_FIELD_W(u16, sub_va, 0x24, 0);
    DS_FIELD_W(u8, this_va, 0x1BC, 0);

    s_va = DS_FIELD_R(ds_ptr, this_va, 0xDC);
    tab_va = (ds_ptr)((u32) s_va + (u32) DS_FIELD_R(u16, s_va, 0xE));
    p_va = (ds_ptr)((u32) s_va + (u32) DS_FIELD_R(u32, tab_va, 0xC));
    t_va = (ds_ptr)((u32) p_va + 0x40u);
    idx = DS_FIELD_R(u16, t_va, 0x6);
    val = DS_FIELD_R(u16, t_va, (u32) idx);
    q_va = (ds_ptr)((u32) t_va + (u32) idx + ((u32) val << 1));
    w = DS_FIELD_R(u32, q_va, 0x4);
    result_va = (ds_ptr)((u32) t_va + (u32) w);
    DS_FIELD_W(ds_ptr, this_va, 0x218, result_va);
    DS_FIELD_W(ds_ptr, this_va, 0x21C, (ds_ptr)((u32) result_va + 0x10u));
    return this_va;
}
