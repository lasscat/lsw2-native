/* Converted from lsw2-cpp (func_01ffa408) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reads the next halfword from *cursor and advances the cursor past it. */
u16 func_01ffa408(ds_ptr cursor_va) {
    u16 *cursor = (cursor_va != 0u) ? DS_PTR(u16, cursor_va) : NULL;
    u16 *p    = *cursor;
    u16 value = *p++;
    *cursor   = p;
    return value;
}
