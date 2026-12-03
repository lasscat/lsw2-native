/* Converted from lsw2-cpp (func_0205c8d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* arg1 is a stream cursor: the two reads pull two 16 bit values out of it.
 * arg0 is an array of objects, arg2 selects one of them.
 */
s32 func_0205c8d4(ds_ptr arg0_va, s32 arg1, s32 arg2, s32 arg3) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 type = func_01ffa408(arg1);
    s32 flag = func_01ffa408(arg1);
    func_0205c274(arg0[arg2], type, flag);
    func_0205c0f0(arg0[arg2], arg1, arg3);
    return 1;
}
