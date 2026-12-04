/* Converted from lsw2-cpp (func_020be9f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020be9f8(ds_ptr object, ds_ptr in_va) {
    ds_ptr cursor = func_020be664(object, in_va);
    u32 value     = DS_FIELD_R(u32, cursor, 0x0u);

    DS_FIELD_W(u32, object, 0x14u, value);
    return cursor + 4u;
}
