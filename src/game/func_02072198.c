/* Converted from lsw2-cpp (func_02072198) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02072198(s32 arg0) {
    ds_ptr obj;

    func_020b01a8();
    while ((func_020b01bc() != 0) && (func_020b01bc() != 5) && (func_020b01bc() != 1)) {
    }
    obj = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(obj, 4u, void (*)(ds_ptr), obj);
    obj = DS_GLOBAL(ds_ptr, data_0210b348);
    if (DS_VCALL(obj, 0x50u, s32 (*)(ds_ptr), obj) == 0) {
        do {
            obj = DS_GLOBAL(ds_ptr, data_0210b348);
            DS_VCALL(obj, 8u, void (*)(ds_ptr), obj);
            obj = DS_GLOBAL(ds_ptr, data_0210b348);
        } while (DS_VCALL(obj, 0x50u, s32 (*)(ds_ptr), obj) == 0);
    }
    game_state_request_transition(DS_ADDR(data_02102900), 0x20, 1, 0, 1, 0);
}
