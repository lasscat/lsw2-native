/* Converted from lsw2-cpp (func_0204d27c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The value argument is passed in a register, but in a variadic function the
 * register save area is what the compiler reads it back from. */
typedef struct {
    s32 v;} UnkVal;

void func_0204d27c(ds_ptr arg0, s32 arg1, ...) {
    DS_FIELD_W(s32, arg0, 0x28, arg1);
    DS_FIELD_W(s32, arg0, 0x18, arg1);
    DS_FIELD_W(s32, arg0, 0x20,
               DS_FIELD_R(s32, arg0, 0x2c) + DS_FIELD_R(s32, arg0, 0x28));
}
