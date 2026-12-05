/* Converted from lsw2-cpp (func_0202d444) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

/* Candidate record (object, distance); the caller func_0202d044 gets the list from func_0202d2bc. */
typedef struct Entry {
    ds_ptr obj;
    s32 dist;} Entry;

enum {
    LIFT_Y        = 0x2000, /* probe points are raised by 2.0 (fixed point 20.12) */
    MIN_CLEARANCE = 0x2000, /* same threshold as func_02027124 / func_0202db94 */
};

/* Copies the position at +0xb0 of an object into the DS buffer `out` and raises it by LIFT_Y. */
static inline void get_lifted_pos(ds_ptr out, ds_ptr o) {
    DS_FIELD_W(s32, out, 0, DS_FIELD_R(s32, o, 0xb0));
    DS_FIELD_W(s32, out, 4, DS_FIELD_R(s32, o, 0xb4));
    DS_FIELD_W(s32, out, 8, DS_FIELD_R(s32, o, 0xb8) + LIFT_Y);
}

/* Returns the first of the `count` candidates in `list` that passes two checks from `obj`, else NULL
 * (arg0 is not used). For each candidate func_0204f9bc probes from obj's lifted position towards the
 * candidate's (it hands to - from on to func_01ff97c4). When the result distance is at least
 * MIN_CLEARANCE, field +0x28 of both objects is set to DS_GLOBAL(s32, data_021019d8) + 1 and
 * func_0200a6c4(from, to, {0, 0}, 2, 7, 1) is called; the candidate is returned when that yields 0. */
ds_ptr func_0202d444(ds_ptr arg0, ds_ptr obj, ds_ptr list_va, u32 count) {
    Entry *list = (list_va != 0u) ? DS_PTR(Entry, list_va) : NULL;
    ds_ptr mark;
    ds_ptr from;
    ds_ptr to;
    ds_ptr result;
    ds_ptr zeros;
    u32 i;

    mark = ds_stack_mark();
    from = ds_stack_alloc(12);
    to = ds_stack_alloc(12);
    result = ds_stack_alloc(8);
    zeros = ds_stack_alloc(8);

    get_lifted_pos(from, obj);

    for (i = 0; i < count; i++) {
        get_lifted_pos(to, list[i].obj);
        func_0204f9bc(result, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x384), from, to, 0);
        if (DS_FIELD_R(s32, result, 4) >= MIN_CLEARANCE) {
            DS_FIELD_W(s32, zeros, 0, 0);
            DS_FIELD_W(s32, zeros, 4, 0);
            DS_FIELD_W(s32, obj, 0x28, DS_GLOBAL(s32, data_021019d8) + 1);
            DS_FIELD_W(s32, list[i].obj, 0x28, DS_GLOBAL(s32, data_021019d8) + 1);
            if (func_0200a6c4(from, to, zeros, 2, 7, 1) == 0) {
                ds_ptr found = list[i].obj;
                ds_stack_restore(mark);
                return found;
            }
        }
    }
    ds_stack_restore(mark);
    return 0;
}
