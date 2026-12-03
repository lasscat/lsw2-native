/* Converted from lsw2-cpp (func_02004b78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* ARM wrapper: the tail call leaves r1 (arg1) untouched, so it reaches
 * func_0202c1d4 as its second argument. */
void func_02004b78(ds_ptr obj, s32 arg1) { func_0202c1d4(obj + 0x5E0, arg1); }
