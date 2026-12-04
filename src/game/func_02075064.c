/* Converted from lsw2-cpp (func_02075064) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075064 (216 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct Vec {
    ds_ptr data;
    u32 size;
    u32 capacity;
} Vec;

static inline void push_back(ds_ptr v_va, Vec *v, u32 value) {
    u32 size = v->size;

    if (size < v->capacity) {
        u32 n = size + 1u;

        v->size = n;
        DS_FIELD_W(u32, v->data, (n - 1u) * 4u, value);
        return;
    }
    {
        ds_ptr sp_mark = ds_stack_mark();
        ds_ptr val_va  = ds_stack_alloc(4u);

        DS_FIELD_W(u32, val_va, 0, value);
        func_02075710(v_va, val_va, 0u);
        ds_stack_restore(sp_mark);
    }
}

void func_02075064(ds_ptr v_va, u32 value, u32 idx) {
    Vec *v   = (v_va != 0u) ? DS_PTR(Vec, v_va) : NULL;
    u32 need = idx + 1u;

    if (v->capacity < need) {
        u32 size = v->size;
        if (need > size) {
            func_02075698(v_va, need - size, 0u);
        } else if (need < size) {
            v->size = v->size - (size - need);
        }
    }
    push_back(v_va, v, value);
}
