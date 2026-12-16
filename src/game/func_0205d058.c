/* Converted from lsw2-cpp (func_0205d058) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 game_input_is_disabled(ds_ptr arg0) {
    return DS_FIELD_R(u8, arg0, 0x28);
}
