/* Converted from lsw2-cpp (func_0207086c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207086c(ds_ptr self) {
    ds_ptr obj_va;
    s32 ptr_val;

    (void) self;
    obj_va = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(obj_va, 0x08u, void (*)(ds_ptr), obj_va);
    obj_va = DS_GLOBAL(ds_ptr, data_0210b348);
    if (DS_VCALL(obj_va, 0x50u, s32 (*)(ds_ptr), obj_va) == 0) {
        do {
            obj_va = DS_GLOBAL(ds_ptr, data_0210b348);
            DS_VCALL(obj_va, 0x08u, void (*)(ds_ptr), obj_va);
            obj_va = DS_GLOBAL(ds_ptr, data_0210b348);
        } while (DS_VCALL(obj_va, 0x50u, s32 (*)(ds_ptr), obj_va) == 0);
    }
    DS_GLOBAL(u32, data_027e02a8) &= ~((1u << (u32) DS_GLOBAL(s32, data_027e02a4)) | 0x40u);
    game_save_set_flag(DS_ADDR(data_02104d90), 0xB, 0);
    ptr_val = DS_GLOBAL(s32, data_021092f4);
    if (ptr_val != 0) {
        func_0205e84c(ptr_val);
    }
    DS_GLOBAL(s32, data_021092f4) = 0;
    game_input_set_player_count(DS_ADDR(data_021027f8), 1);
}
