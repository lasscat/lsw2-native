/* Converted from lsw2-cpp (func_01ffa408) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reads the next halfword from the DS address stored in *cursor_va and advances it by 2. */
u16 func_01ffa408(ds_ptr cursor_va) {
    ds_ptr p_va = DS_FIELD_R(ds_ptr, cursor_va, 0);
    u16 value = DS_FIELD_R(u16, p_va, 0);
    DS_FIELD_W(ds_ptr, cursor_va, 0, p_va + 2u);
    return value;
}
