/* Converted from lsw2-cpp (func_020257cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020257cc(ds_ptr arg0, u32 arg1, u32 arg2, ds_ptr arg3) {
    ds_ptr var_r5;
    ds_ptr src_va;
    ds_ptr dst_va;
    ds_ptr var_r1_2;
    ds_ptr temp_r0;
    ds_ptr node;
    ds_ptr var_r2;
    ds_ptr tmp;
    s32 flag;

    func_02011384(arg0, arg1, arg2, (s32) arg3);
    DS_FIELD_W(ds_ptr, arg0, 0x0u, DS_ADDR(data_020fda80));
    DS_FIELD_W(s32, arg0, 0x218u, 0);
    DS_FIELD_W(s32, arg0, 0x21Cu, 0);
    DS_FIELD_W(s32, arg0, 0x220u, 0);
    DS_FIELD_W(ds_ptr, arg0, 0x224u, 0u);
    DS_FIELD_W(ds_ptr, arg0, 0x228u, 0u);
    DS_FIELD_W(u8, arg0, 0x1BCu, 0u);
    if (arg0 + 0x218u != arg0 + 0xB0u) {
        DS_FIELD_W(s32, arg0, 0x218u, DS_FIELD_R(s32, arg0, 0xB0u));
        DS_FIELD_W(s32, arg0, 0x21Cu, DS_FIELD_R(s32, arg0, 0xB4u));
        DS_FIELD_W(s32, arg0, 0x220u, DS_FIELD_R(s32, arg0, 0xB8u));
    }

    var_r5 = func_0205e80c(0x1BCu, 1u, 4);
    if (var_r5 != 0u) {
        ds_ptr sp_mark = ds_stack_mark();
        ds_ptr cfg_va  = ds_stack_alloc(0x48u);

        DS_FIELD_W(s32, cfg_va, 0x24u, 0);
        DS_FIELD_W(s32, cfg_va, 0x28u, 0);
        DS_FIELD_W(s32, cfg_va, 0x2Cu, 0);
        DS_FIELD_W(s32, cfg_va, 0x30u, 0x1000);
        DS_FIELD_W(s32, cfg_va, 0x34u, 0x1000);
        DS_FIELD_W(s32, cfg_va, 0x38u, 0x1000);
        DS_FIELD_W(s16, cfg_va, 0x3Cu, 0);
        DS_FIELD_W(s16, cfg_va, 0x3Eu, 0);
        DS_FIELD_W(s16, cfg_va, 0x40u, 0);
        DS_FIELD_W(u8, cfg_va, 0x44u, 1u);
        DS_FIELD_W(u8, cfg_va, 0x45u, 1u);
        var_r5 = func_0200ff50(var_r5, 0x80, 0x276, (s32) arg2, (s32) cfg_va);
        ds_stack_restore(sp_mark);
    }

    var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x224u);
    node     = (var_r5 != 0u) ? (var_r5 + 4u) : 0u;
    if (var_r1_2 != 0u) {
        var_r2  = DS_FIELD_R(ds_ptr, var_r1_2, 0u);
        temp_r0 = arg0 + 0x224u;
        if (var_r2 != temp_r0) {
            do {
                var_r1_2 = var_r2 + 4u;
                var_r2   = DS_FIELD_R(ds_ptr, var_r2, 4u);
            } while (var_r2 != temp_r0);
        }
        DS_FIELD_W(ds_ptr, var_r1_2, 0u, DS_FIELD_R(ds_ptr, arg0, 0x228u));
    }
    if (node != 0u) {
        DS_FIELD_W(ds_ptr, arg0, 0x224u, node);
        DS_FIELD_W(ds_ptr, arg0, 0x228u, DS_FIELD_R(ds_ptr, node, 0u));
        DS_FIELD_W(ds_ptr, node, 0u, arg0 + 0x224u);
    } else {
        DS_FIELD_W(ds_ptr, arg0, 0x224u, 0u);
        DS_FIELD_W(ds_ptr, arg0, 0x228u, 0u);
    }

    DS_FIELD_W(s32, var_r5, 0x84u, 13);
    DS_FIELD_W(u32, var_r5, 0x8u, (DS_FIELD_R(u32, var_r5, 0x8u) & 0xFFFFFDDEu) | 0x1000000u);
    func_02001990(arg0, 1);

    tmp = func_0205e80c(0x30u, 0u, 4);
    if (tmp != 0u) {
        func_0205c324((s32) tmp);
    }
    DS_FIELD_W(ds_ptr, var_r5, 0x190u, tmp);

    src_va = DS_FIELD_R(ds_ptr, arg0, 0x20u);
    dst_va = func_020082a4((s32) (var_r5 + 0x10u), 5, 0);
    if (dst_va + 0x28u != src_va + 0x28u) {
        DS_FIELD_W(s32, dst_va, 0x28u, DS_FIELD_R(s32, src_va, 0x28u));
        DS_FIELD_W(s32, dst_va, 0x2Cu, DS_FIELD_R(s32, src_va, 0x2Cu));
        DS_FIELD_W(s32, dst_va, 0x30u, DS_FIELD_R(s32, src_va, 0x30u));
    }
    if (dst_va + 0x4u != src_va + 0x4u) {
        DS_FIELD_W(s32, dst_va, 0x4u, DS_FIELD_R(s32, src_va, 0x4u));
        DS_FIELD_W(s32, dst_va, 0x8u, DS_FIELD_R(s32, src_va, 0x8u));
        DS_FIELD_W(s32, dst_va, 0xCu, DS_FIELD_R(s32, src_va, 0xCu));
    }
    DS_FIELD_W(s32, dst_va, 0x10u, DS_FIELD_R(s32, src_va, 0x10u));
    if (dst_va + 0x14u != src_va + 0x14u) {
        DS_FIELD_W(s32, dst_va, 0x14u, DS_FIELD_R(s32, src_va, 0x14u));
        DS_FIELD_W(s32, dst_va, 0x18u, DS_FIELD_R(s32, src_va, 0x18u));
        DS_FIELD_W(s32, dst_va, 0x1Cu, DS_FIELD_R(s32, src_va, 0x1Cu));
    }
    DS_FIELD_W(s32, dst_va, 0x20u, DS_FIELD_R(s32, src_va, 0x20u));
    DS_FIELD_W(u8, dst_va, 0x26u, DS_FIELD_R(u8, src_va, 0x26u));

    if (DS_FIELD_R(s32, var_r5, 0xB0u) != DS_FIELD_R(s32, src_va, 0x4u) ||
        DS_FIELD_R(s32, var_r5, 0xB4u) != DS_FIELD_R(s32, src_va, 0x8u) ||
        DS_FIELD_R(s32, var_r5, 0xB8u) != DS_FIELD_R(s32, src_va, 0xCu)) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag != 0) {
        if (var_r5 + 0xB0u != src_va + 0x4u) {
            DS_FIELD_W(s32, var_r5, 0xB0u, DS_FIELD_R(s32, src_va, 0x4u));
            DS_FIELD_W(s32, var_r5, 0xB4u, DS_FIELD_R(s32, src_va, 0x8u));
            DS_FIELD_W(s32, var_r5, 0xB8u, DS_FIELD_R(s32, src_va, 0xCu));
        }
        DS_FIELD_W(u8, var_r5, 0xD1u, 1u);
    }

    func_0205c628(DS_FIELD_R(ds_ptr, var_r5, 0x190u), 1);
    func_02055128(DS_ADDR(data_021094ac), var_r5);
    if (arg1 == 0xE5u) {
        DS_FIELD_W(u32, arg0, 0x8u, DS_FIELD_R(u32, arg0, 0x8u) & 0xFFFFFDFEu);
    }
    return arg0;
}
