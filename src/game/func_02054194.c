/* Converted from lsw2-cpp (func_02054194) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    unsigned short x;
    unsigned short y;} PackedCoordinates;

typedef struct {
    s32 x;
    s32 y;} FixedCoordinates;

s32 func_02054194(ds_ptr source, s32 flag) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr c_va = ds_stack_alloc(sizeof(FixedCoordinates));
    FixedCoordinates *c = DS_PTR(FixedCoordinates, c_va);
    s32 x;
    s32 y;
    s32 r;

    func_02054178(c_va, source);
    x = c->x >> 12;
    y = c->y >> 12;
    r = x * y;
    if (flag == 0) {
        r *= 2;
    }
    ds_stack_restore(mark);
    return (r + 3) & ~3;
}
