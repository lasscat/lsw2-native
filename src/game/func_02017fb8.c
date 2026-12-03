/* Converted from lsw2-cpp (func_02017fb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* A halfword-sized argument that the callee reads back as a u16. */
typedef struct {
    u16 v;} HalfWordArg;

/* A word-sized argument (a radius) passed by value. */
typedef struct {
    s32 v;} WordArg;

/* Checks whether the two objects are close enough: the threshold test comes
 * first, the distance check (done on the positions at +0xb0) afterwards. */
s32 func_02017fb8(ds_ptr a0, ds_ptr a1, s32 a2, u16 a3) {
    if (func_02018010(a0, a1, a3) == 0) {
        return 0;
    }
    return func_0200aef8(a0 + 0xb0, a1 + 0xb0, a2);
}
