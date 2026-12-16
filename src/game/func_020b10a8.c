/* Converted from lsw2-cpp (func_020b10a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b10a8(ds_ptr arg0) {
    ds_ptr obj_b348;

    func_0207281c();
    obj_b348 = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(obj_b348, 0x4Cu, void (*)(ds_ptr, s32), obj_b348, 1);
    DS_FIELD_W(s8, arg0, 0xCu, 5);
    DS_FIELD_W(s8, arg0, 6u, 1);
    game_save_set_flag((s32)DS_ADDR(data_02104d90), 0xB, 1);
}
