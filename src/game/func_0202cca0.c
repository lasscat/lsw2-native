/* Converted from lsw2-cpp (func_0202cca0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* 20-byte rows in DS_ADDR(data_020fdc60): thresholds at +0/+4/+8,
   next at +13, choices (ds_ptr) at +16. */
enum {
    ROW_STRIDE = 20,
    ROW_NEXT   = 13,
    ROW_CHOICES = 16
};

typedef struct {
    u8 type;
    u8 pad[0x23];} Ent;

/* FAKE: rd() is a pass-through load helper; reading through it keeps the threshold load order of the target */
static inline s32 rd(ds_ptr p_va) {
    return DS_FIELD_R(s32, p_va, 0);
}

/*
 * Picks a code for object->+4 (obj). func_0202cc80 stores the result in
 * object->+9 and passes it to func_02004b78.
 * Returns 0 if obj->+8 has any of bits 0x802 set. Returns 0x23 if obj->+0x6b0
 * is set and func_020835fc(obj->+0x6b0, obj + 0xb0) returns 0.
 * Otherwise:
 * - state = DS_ADDR(data_020ecea0)[func_0202cb7c(obj + 0x5e0)].
 * - kind (the row of DS_ADDR(data_020fdc60), 20-byte rows) starts as object->+8.
 * - kind becomes 4 when func_020867ec(DS_ADDR(data_02104d90), 9) is nonzero and the
 *   DS_ADDR(data_020f6bab) entry for obj->+0x6c3 has type 0, 2 or 3.
 * - kind becomes row[kind].next when s16 obj->+0x6b6 < (s16 obj->+0x6b8 >> 1).
 * For state 9 the entry from func_0202cb44(obj + 0x5e0) decides:
 * - none: state 6.
 * - entry +0xc in 1..2 and entry +0x182 == 0x71: returns 0x20.
 * - otherwise func_02007eb4 gives d from obj + 0xb0 and entry + 0xb0. State is
 *   5 if func_020835fc rejects the entry. If not, row thr0/thr1/thr2 bands pick
 *   it: below thr0 gives 4 or 3 (by bit 2 of obj->+0x1a8), below thr1 gives 2,
 *   below thr2 gives 1, else 0.
 * Always clears bit 2 of obj->+0x1a8. Unless returning 0x20, it returns
 * func_0202cc34(object, row[kind].choices + state * 10).
 */
u32 func_0202cca0(ds_ptr object) {
    ds_ptr p_va = DS_FIELD_R(ds_ptr, object, 4);
    ds_ptr mark;
    ds_ptr d_va;
    ds_ptr e_va;
    ds_ptr q_va;
    u8 state;
    u8 kind;
    u32 result;
    s32 d;
    s32 dist;
    u32 off;

    if ((DS_FIELD_R(u32, p_va, 8) & 0x802u) != 0u) {
        return 0u;
    }
    {
        ds_ptr hook_va = DS_FIELD_R(ds_ptr, p_va, 0x6b0);
        if (hook_va != 0u) {
            if (func_020835fc(hook_va, (u32) p_va + 0xb0u) == 0) {
                return 0x23u;
            }
        }
    }
    state = DS_FIELD_R(u8, DS_ADDR(data_020ecea0),
                       (u32) func_0202cb7c((u32) p_va + 0x5e0u));
    kind = DS_FIELD_R(u8, object, 8);
    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 9) != 0) {
        u8 t = DS_FIELD_R(u8, DS_ADDR(data_020f6bab),
                          (u32) DS_FIELD_R(u8, p_va, 0x6c3) * 0x24u);
        if (t == 2u || t == 0u || t == 3u) {
            kind = 4;
        }
    }
    p_va = DS_FIELD_R(ds_ptr, object, 4);
    if (DS_FIELD_R(s16, p_va, 0x6b6) < (DS_FIELD_R(s16, p_va, 0x6b8) >> 1)) {
        kind = DS_FIELD_R(u8, DS_ADDR(data_020fdc60),
                          (u32) kind * ROW_STRIDE + ROW_NEXT);
    }
    result = 0u;
    if (state == 9u) {
        e_va = (ds_ptr) func_0202cb44((u32) p_va + 0x5e0u);
        q_va = 0u;
        if (e_va != 0u && (u32) (DS_FIELD_R(u16, e_va, 0xc) - 1u) <= 1u) {
            q_va = e_va;
        }
        if (e_va == 0u) {
            state = 6;
        } else if (q_va != 0u && DS_FIELD_R(u16, q_va, 0x182) == 0x71u) {
            result = 0x20u;
        } else {
            mark = ds_stack_mark();
            d_va = ds_stack_alloc(4u); /* ARM sp+0: s32 out passed as DS address */
            func_02007eb4(d_va, (u32) p_va + 0xb0u, (u32) e_va + 0xb0u);
            d = DS_FIELD_R(s32, d_va, 0);
            {
                ds_ptr hook_va = DS_FIELD_R(ds_ptr, p_va, 0x6b0);
                if (hook_va != 0u
                    && func_020835fc(hook_va, (u32) e_va + 0xb0u) == 0) {
                    state = 5;
                } else {
                    off = (u32) kind * ROW_STRIDE;
                    dist = d;
                    if (d < rd((ds_ptr) ((u32) DS_ADDR(data_020fdc60) + off))) {
                        if ((DS_FIELD_R(u16, p_va, 0x1a8) & 2u) != 0u) {
                            state = 4;
                        } else {
                            state = 3;
                        }
                    } else if (dist < DS_FIELD_R(s32, DS_ADDR(data_020fdc60),
                                                 off + 4u)) {
                        state = 2;
                    } else if (dist < DS_FIELD_R(s32, DS_ADDR(data_020fdc60),
                                                 off + 8u)) {
                        state = 1;
                    } else {
                        state = 0;
                    }
                }
            }
            ds_stack_restore(mark);
        }
    }
    DS_FIELD_W(u16, p_va, 0x1a8,
               (u16) (DS_FIELD_R(u16, p_va, 0x1a8) & ~2u));
    if (result == 0u) {
        ds_ptr choices_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020fdc60),
                                       (u32) kind * ROW_STRIDE + ROW_CHOICES);
        result = func_0202cc34((s32) object,
                               (ds_ptr) ((u32) choices_va + (u32) state * 10u));
    }
    return result;
}
