/* Converted from lsw2-cpp (func_01ffa41c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reads the next 32-bit word from a stream cursor and advances the cursor by one word
 * (callers such as func_0205bec8 read successive fields this way). */
s32 func_01ffa41c(ds_ptr cursor_va) {
    s32 *cursor = (cursor_va != 0u) ? DS_PTR(s32, cursor_va) : NULL;
    s32 *p    = *cursor;
    s32 value = *p++;
    *cursor   = p;
    return value;
}
