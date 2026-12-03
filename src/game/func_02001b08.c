/* Converted from lsw2-cpp (func_02001b08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The value argument is passed in a register, but in a variadic function the
 * register save area is what the compiler reads it back from. */
typedef struct {
    s32 v;} UnkVal;

void func_02001b08(ds_ptr arg0, s32 arg1, ...) {
    func_02010384(arg0, arg1);
}
