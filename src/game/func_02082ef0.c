/* Converted from lsw2-cpp (func_02082ef0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered C++ Node/Obj classes to C11. Vectors live in the DS arena; all field
 * addresses are the exact byte offsets from the frozen ARM window. */

typedef void (*FnRelease)(ds_ptr);
typedef void (*FnSlot24)(ds_ptr, s32, s32, s32, s32);

static inline s32 vec_ne(ds_ptr a, ds_ptr b) {
    return DS_FIELD_R(s32, a, 0) != DS_FIELD_R(s32, b, 0) ||
           DS_FIELD_R(s32, a, 4) != DS_FIELD_R(s32, b, 4) ||
           DS_FIELD_R(s32, a, 8) != DS_FIELD_R(s32, b, 8);
}

static inline void vec_set(ds_ptr d, ds_ptr s) {
    if (d != s) {
        DS_FIELD_W(s32, d, 0, DS_FIELD_R(s32, s, 0));
        DS_FIELD_W(s32, d, 4, DS_FIELD_R(s32, s, 4));
        DS_FIELD_W(s32, d, 8, DS_FIELD_R(s32, s, 8));
    }
}

static inline void node_set_pos(ds_ptr n, ds_ptr v) {
    if (vec_ne(n + 0xB0, v)) {
        vec_set(n + 0xB0, v);
        DS_FIELD_W(u8, n, 0xD1, 1);
    }
}

static inline void node_set_scale(ds_ptr n, ds_ptr v) {
    if (vec_ne(n + 0xBC, v)) {
        vec_set(n + 0xBC, v);
        DS_FIELD_W(u8, n, 0xD1, 1);
    }
}

void func_02082ef0(ds_ptr self_va, s32 sel) {
    ds_ptr node_va;
    ds_ptr mem;
    ds_ptr mark;
    ds_ptr cfg_va;
    ds_ptr v_va;
    ds_ptr out_va;
    ds_ptr pair_va;
    ds_ptr q_va;
    s32 id;

    if (DS_FIELD_R(s32, self_va, 0x100) == sel) {
        return;
    }
    DS_FIELD_W(s32, self_va, 0x100, sel);
    node_va = DS_FIELD_R(ds_ptr, self_va, 0xE8);
    if (node_va != 0) {
        DS_VCALL(node_va, 0x04, FnRelease, node_va);
    }
    DS_FIELD_W(ds_ptr, self_va, 0xE8, 0);

    if (sel != -1) {
        id  = func_020833b0(self_va, sel);
        mem = func_0205e80c(0x1BC, 3, 4);

        if (mem != 0) {
            mark   = ds_stack_mark();
            cfg_va = ds_stack_alloc(0x48);
            DS_FIELD_W(s32, cfg_va, 0x24, 0);
            DS_FIELD_W(s32, cfg_va, 0x28, 0);
            DS_FIELD_W(s32, cfg_va, 0x2C, 0);
            DS_FIELD_W(s32, cfg_va, 0x30, 0x1000);
            DS_FIELD_W(s32, cfg_va, 0x34, 0x1000);
            DS_FIELD_W(s32, cfg_va, 0x38, 0x1000);
            DS_FIELD_W(s16, cfg_va, 0x3C, 0);
            DS_FIELD_W(s16, cfg_va, 0x3E, 0);
            DS_FIELD_W(s16, cfg_va, 0x40, 0);
            DS_FIELD_W(u8, cfg_va, 0x44, 1);
            DS_FIELD_W(u8, cfg_va, 0x45, 1);
            mem = func_0200ff50(mem, 4, id, 1, (s32)cfg_va);
            ds_stack_restore(mark);
        }
        DS_FIELD_W(ds_ptr, self_va, 0xE8, mem);
        DS_VCALL(mem, 0x24, FnSlot24, mem, 0x62, 1, 1, 0);

        mark = ds_stack_mark();
        v_va = ds_stack_alloc(0x0C);
        DS_FIELD_W(s32, v_va, 0, 0xE4000);
        DS_FIELD_W(s32, v_va, 4, 0x3E000);
        DS_FIELD_W(s32, v_va, 8, 0xE4000 - 0x1AC000);
        node_set_pos(DS_FIELD_R(ds_ptr, self_va, 0xE8), v_va);

        DS_FIELD_W(s32, v_va, 0, 0x6000);
        DS_FIELD_W(s32, v_va, 4, 0x6000);
        DS_FIELD_W(s32, v_va, 8, 0x6000);
        node_set_scale(DS_FIELD_R(ds_ptr, self_va, 0xE8), v_va);
        ds_stack_restore(mark);

        mark     = ds_stack_mark();
        out_va   = ds_stack_alloc(8);
        pair_va  = ds_stack_alloc(4);
        q_va     = ds_stack_alloc(4);
        DS_FIELD_W(s16, pair_va, 0, 0x1B);
        DS_FIELD_W(s16, pair_va, 2, 0xC);
        DS_FIELD_W(u8, q_va, 0, 0xC);
        DS_FIELD_W(u8, q_va, 1, 0x24);
        DS_FIELD_W(u8, q_va, 2, 4);
        DS_FIELD_W(u8, q_va, 3, 6);
        func_02054c80(out_va, self_va + 0x50, 0x59E, 0x10D, 1, 0x10, 0, 0,
                      pair_va, DS_FIELD_R(s32, q_va, 0));
        ds_stack_restore(mark);
    } else {
        mark    = ds_stack_mark();
        out_va  = ds_stack_alloc(8);
        pair_va = ds_stack_alloc(4);
        q_va    = ds_stack_alloc(4);
        DS_FIELD_W(s16, pair_va, 0, 0x1B);
        DS_FIELD_W(s16, pair_va, 2, 0xC);
        DS_FIELD_W(u8, q_va, 0, 8);
        DS_FIELD_W(u8, q_va, 1, 0x24);
        DS_FIELD_W(u8, q_va, 2, 4);
        DS_FIELD_W(u8, q_va, 3, 6);
        func_02054c80(out_va, self_va + 0x50, 0x59E, 0x10D, 1, 0x10, 0, 0,
                      pair_va, DS_FIELD_R(s32, q_va, 0));
        ds_stack_restore(mark);
    }
}
