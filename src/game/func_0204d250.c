/* Converted from lsw2-cpp (func_0204d250) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Same shape as func_0204d27c: the value argument is read back from the
 * variadic register save area. */
typedef struct {
    s32 v;} UnkVal;

void func_0204d250(ds_ptr arg0, s32 arg1, ...) {
    *(s32 *) (arg0 + 0x2c) = arg1.v;
    *(s32 *) (arg0 + 0x14) = arg1.v;
    *(s32 *) (arg0 + 0x1c) = arg1.v;
    *(s32 *) (arg0 + 0x20) = *(s32 *) (arg0 + 0x2c) + *(s32 *) (arg0 + 0x28);
}
