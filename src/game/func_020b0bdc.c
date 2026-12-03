/* Converted from lsw2-cpp (func_020b0bdc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020b0bdc(void) {
    void *temp_r4;

    if (DS_GLOBAL(ds_ptr, data_021092f4) == NULL) {
        return 0;
    }
    temp_r4                         = DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_021092f4), 4)(DS_GLOBAL(ds_ptr, data_021092f4));
    DS_FIELD_W(s16, temp_r4, 0x66, DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 0x28)(DS_GLOBAL(ds_ptr, data_0210b348)));
    if (DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_021092f4), 0x24)(DS_GLOBAL(ds_ptr, data_021092f4)) != 0) {
        func_020ad21c(temp_r4);
    }
    return DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_021092f4), 0xC)(DS_GLOBAL(ds_ptr, data_021092f4));
}
