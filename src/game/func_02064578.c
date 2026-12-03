/* Converted from lsw2-cpp (func_02064578) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02064578(ds_ptr arg0_va) {
    s8 *arg0 = (arg0_va != 0u) ? DS_PTR(s8, arg0_va) : NULL;
    *arg0 = 0;
    func_0205e624(arg0 + 2, 0, 0x28);
    func_0205e624(arg0 + 0x2A, 0, 0x20);
    func_0205e624(arg0 + 0x4A, 0, 0xC);
    return arg0;
}
