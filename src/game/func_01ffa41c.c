/* Converted from lsw2-cpp (func_01ffa41c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reads the next 32-bit word from the DS address stored in *cursor_va and advances it by 4. */
s32 func_01ffa41c(ds_ptr cursor_va) {
    ds_ptr p_va = DS_FIELD_R(ds_ptr, cursor_va, 0);
    s32 value = DS_FIELD_R(s32, p_va, 0);
    DS_FIELD_W(ds_ptr, cursor_va, 0, p_va + 4u);
    return value;
}
