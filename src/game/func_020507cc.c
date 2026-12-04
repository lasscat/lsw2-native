/* Converted from lsw2-cpp (func_020507cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Pair {
    s32 in[3];
    s32 out[3];} Pair;
typedef struct V {
    s32 x;
    s32 y;
    s32 z;} V;

void func_020507cc(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    ds_ptr mark;
    ds_ptr p;
    s32 temp_r1;
    s32 temp_r2;
    s32 temp_r3;
    V *v;
    s32 var_r0;

    mark = ds_stack_mark();
    p = ds_stack_alloc(sizeof(Pair));
    func_0204a124(p, arg2 + 0x10, arg3 + 0x30);
    v        = DS_PTR(V, p);
    temp_r3  = v->z >> 1;
    temp_r2  = v->y >> 1;
    temp_r1  = v->x;
    DS_FIELD_W(s32, p, 0x10, temp_r2);
    DS_FIELD_W(s32, p, 0x14, temp_r3);
    DS_FIELD_W(s32, p, 0xc, temp_r1 >> 1);
    var_r0   = ((DS_FIELD_R(s32, arg0, 0x28) == (temp_r1 >> 1)) && (temp_r2 == DS_FIELD_R(s32, arg0, 0x2C)) &&
               (temp_r3 == DS_FIELD_R(s32, arg0, 0x30)))
                    ? 0
                    : 1;
    if (var_r0 != 0) {
        func_0205084c(arg0, (ds_ptr) ((u32) p + 0xc));
    }
    ds_stack_restore(mark);
}
