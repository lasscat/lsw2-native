/* Converted from lsw2-cpp (func_020be7e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020be7e8 (24 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_020be7e8(ds_ptr object) {
    u32 *cursor                    = func_020be664(object);
    u32 value                      = *cursor++;
    DS_FIELD_W(u32, object, 0x14, value);
    return cursor;
}
