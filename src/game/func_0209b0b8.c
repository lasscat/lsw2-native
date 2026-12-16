/* Converted from lsw2-cpp (func_0209b0b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209b0b8 (452 bytes).
 *
 * The 12-byte triple in "v" is the "default position" copy of
 * DS_GLOBAL(Tri, data_020ff9b4); it is refreshed from a scene object (offset 0xb0) and then
 * handed to func_0209b27c together with the per-slot target objects.
 *
 * DS_ADDR(data_0210930c) is used as a byte array: element i holds a scene pointer at
 * byte offset 0x4c.  The loop walks four slots and skips the active one
 * (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)).
 */
/* 12-byte position triple. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;} Tri;

void func_0209b0b8(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr v_va;
    Tri *v;
    ds_ptr obj;
    ds_ptr p;
    u8 i;

    mark = ds_stack_mark();
    v_va = ds_stack_alloc(0xc);
    v = DS_PTR(Tri, v_va);

    game_state_push_slot(0);

    v->x = 0;
    v->y = 0;
    v->z = 0;
    if (v_va != DS_ADDR(data_020ff9b4)) {
        v->x = DS_GLOBAL(Tri, data_020ff9b4).x;
        v->y = DS_GLOBAL(Tri, data_020ff9b4).y;
        v->z = DS_GLOBAL(Tri, data_020ff9b4).z;
    }

    obj = func_020931b0(DS_ADDR(data_0210930c), 0x17);
    if (obj != 0u) {
        if (v_va != (u32)obj + 0xb0) {
            v->x = DS_PTR(Tri, (u32)obj + 0xb0)->x;
            v->y = DS_PTR(Tri, (u32)obj + 0xb0)->y;
            v->z = DS_PTR(Tri, (u32)obj + 0xb0)->z;
        }
        func_0209b27c(arg0, v_va, DS_FIELD_R(ds_ptr, arg0, 0x78));
    } else {
        ds_ptr q = DS_FIELD_R(ds_ptr, arg0, 0x78);
        DS_FIELD_R(u32, q, 8) &= ~1u;
    }

    for (i = 0; i < 4; i++) {
        if (i == DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
            continue;
        }
        p = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32)i * 4, 0x4c);
        if (p != 0u && DS_FIELD_R(u16, p, 0x6f0) == 0xea) {
            if (v_va != (u32)p + 0xb0) {
                v->x = DS_PTR(Tri, (u32)p + 0xb0)->x;
                v->y = DS_PTR(Tri, (u32)p + 0xb0)->y;
                v->z = DS_PTR(Tri, (u32)p + 0xb0)->z;
            }
            func_0209b27c(arg0, v_va, DS_FIELD_R(ds_ptr, arg0 + (u32)i * 4, 0x68));
            DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, arg0, 0x78), 8) |= 1u;
            func_0209b27c(arg0, v_va, DS_FIELD_R(ds_ptr, arg0, 0x78));
        } else if (p != 0u) {
            if (v_va != (u32)p + 0xb0) {
                v->x = DS_PTR(Tri, (u32)p + 0xb0)->x;
                v->y = DS_PTR(Tri, (u32)p + 0xb0)->y;
                v->z = DS_PTR(Tri, (u32)p + 0xb0)->z;
            }
            func_0209b27c(arg0, v_va, DS_FIELD_R(ds_ptr, arg0 + (u32)i * 4, 0x68));
        } else {
            ds_ptr q = DS_FIELD_R(ds_ptr, arg0 + (u32)i * 4, 0x68);
            DS_FIELD_R(u32, q, 8) &= ~1u;
        }
    }

    game_state_pop_slot();
    ds_stack_restore(mark);
}
