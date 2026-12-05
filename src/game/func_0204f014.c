/* Converted from lsw2-cpp (func_0204f014) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204f014 (472 bytes).
 *
 * Fills the result object: clears it, computes a world position through
 * func_0204da60, optionally offsets it by an attachment node, asks
 * func_01ff9f20 for the visible area and finally copies the result of
 * func_0204ec14 back into the object.
 */
void func_0204f014(ds_ptr out_va, ds_ptr a1_va, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9) {
    ds_ptr out;
    ds_ptr a1;
    ds_ptr v_va;
    ds_ptr s_va;
    ds_ptr tmp_va;
    ds_ptr p;
    ds_ptr mark;
    s32 flag;

    out = (out_va != 0u) ? out_va : 0u;
    a1  = (a1_va != 0u) ? a1_va : 0u;
    mark   = ds_stack_mark();
    v_va   = ds_stack_alloc(12);
    s_va   = ds_stack_alloc(28);
    tmp_va = ds_stack_alloc(40);

    DS_FIELD_W(s32, out, 0x00, 0);
    DS_FIELD_W(s32, out, 0x04, 0);
    DS_FIELD_W(s32, out, 0x08, 0);
    DS_FIELD_W(s32, out, 0x0C, 0);
    DS_FIELD_W(s32, out, 0x10, 0);
    DS_FIELD_W(s32, out, 0x14, 0);
    DS_FIELD_W(s32, out, 0x18, 0);
    DS_FIELD_W(s32, out, 0x1C, 0);
    DS_FIELD_W(s32, out, 0x20, 0);
    DS_FIELD_W(s32, out, 0x24, 0);

    func_0204da60(v_va, a3, a5);

    flag = 0;
    if (DS_FIELD_R(u8, a1, 0x40) != 0 && DS_FIELD_R(u8, a1, 0x41) != 0) {
        p = DS_FIELD_R(ds_ptr, a1, 0x54);
        if (p != 0) {
            p -= 4;
        }
        if (p != 0) {
            flag = 1;
        }
    }
    if (flag != 0) {
        p = DS_FIELD_R(ds_ptr, a1, 0x54);
        if (p != 0) {
            p -= 4;
        }
        DS_FIELD_W(s32, v_va, 0x00, DS_FIELD_R(s32, v_va, 0x00) + DS_FIELD_R(s32, p, 0x78));
        DS_FIELD_W(s32, v_va, 0x04, DS_FIELD_R(s32, v_va, 0x04) + DS_FIELD_R(s32, p, 0x7C));
        DS_FIELD_W(s32, v_va, 0x08, DS_FIELD_R(s32, v_va, 0x08) + DS_FIELD_R(s32, p, 0x80));
    }

    DS_FIELD_W(s32, s_va, 0x00, 0);
    DS_FIELD_W(s32, s_va, 0x04, 0);
    DS_FIELD_W(s32, s_va, 0x08, 0);
    DS_FIELD_W(s32, s_va, 0x0C, 0);
    DS_FIELD_W(s32, s_va, 0x10, 0x2000);
    DS_FIELD_W(s32, s_va, 0x14, 0);
    DS_FIELD_W(s32, s_va, 0x18, 0);

    {
        ds_ptr node = DS_FIELD_R(ds_ptr, a1, 0x20);
        if (node != 0 && DS_FIELD_R(u8, node, 0x26) != 0) {
            func_01ff9f20(a1, node, v_va, s_va);
        }
    }

    if (DS_FIELD_R(s32, s_va, 0x10) <= 0x1000) {
        DS_FIELD_W(s32, out, 0x24, DS_FIELD_R(s32, s_va, 0x18));
        ds_stack_restore(mark);
        return;
    }

    func_0204ec14(tmp_va, a1, a2, v_va, a4, a5, a6, a7, a8, a9);

    if (out != tmp_va) {
        DS_FIELD_W(s32, out, 0x00, DS_FIELD_R(s32, tmp_va, 0x00));
        DS_FIELD_W(s32, out, 0x04, DS_FIELD_R(s32, tmp_va, 0x04));
        DS_FIELD_W(s32, out, 0x08, DS_FIELD_R(s32, tmp_va, 0x08));
    }
    DS_FIELD_W(s32, out, 0x0C, DS_FIELD_R(s32, tmp_va, 0x0C));
    DS_FIELD_W(s32, out, 0x10, DS_FIELD_R(s32, tmp_va, 0x10));
    DS_FIELD_W(s32, out, 0x14, DS_FIELD_R(s32, tmp_va, 0x14));
    if (out + 0x18 != tmp_va + 0x18) {
        DS_FIELD_W(s32, out, 0x18, DS_FIELD_R(s32, tmp_va, 0x18));
        DS_FIELD_W(s32, out, 0x1C, DS_FIELD_R(s32, tmp_va, 0x1C));
        DS_FIELD_W(s32, out, 0x20, DS_FIELD_R(s32, tmp_va, 0x20));
    }
    DS_FIELD_W(s32, out, 0x24, DS_FIELD_R(s32, tmp_va, 0x24));
    ds_stack_restore(mark);
}
