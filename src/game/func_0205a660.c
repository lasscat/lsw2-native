/* Converted from lsw2-cpp (func_0205a660) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 (*fn_t)(s32 *, s32, s32);

void func_0205a660(ds_ptr p, s32 a1, s32 a2, s32 a3) {
    s32 n;
    s32 *q;
    fn_t fn;
    s32 ret;
    s32 shift;

    n = *(s32 *) (p + 0x28);
    q = (s32 *) (p + (n >> 1));
    if (n & 1) {
        fn = *(fn_t *) ((u8 *) (*(s32 *) q) + *(s32 *) (p + 0x24));
    } else {
        fn = *(fn_t *) (p + 0x24);
    }
    ret   = fn(q, a1, a2);
    shift = (a1 & 1) * 4;
    *(u8 *) (*(s32 *) p + ret) &= ~(0xf << shift);
    *(u8 *) (*(s32 *) p + ret) |= (a3 & 0xf) << shift;
}
