/* Converted from lsw2-cpp (func_020bedec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* A 12-byte entry: three 32-bit words. */
typedef struct {
    s32 a;
    s32 b;
    s32 c;} Tri;

/*
 * Copies the element held in DS_ADDR(data_020ff9b4) into slot a1[0x13] of the
 * table in DS_ADDR(data_0210e9f4).  If that slot already is DS_ADDR(data_020ff9b4) there is
 * nothing to do.
 */
void func_020bedec(ds_ptr a0, ds_ptr a1_va) {
    s32 *a1 = (a1_va != 0u) ? DS_PTR(s32, a1_va) : NULL;
    Tri *dst = DS_ADDR(data_0210e9f4)[a1[0x13]];
    if (dst != DS_ADDR(data_020ff9b4)[0]) {
        dst->a = DS_ADDR(data_020ff9b4)[0].a;
        dst->b = DS_ADDR(data_020ff9b4)[0].b;
        dst->c = DS_ADDR(data_020ff9b4)[0].c;
    }
}
