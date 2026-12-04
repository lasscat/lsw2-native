/* Converted from lsw2-cpp (func_02055660) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02055660 (36 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_02055660(ds_ptr object) {
    u32 row        = DS_FIELD_R(u32, object, 4);
    u32 column     = DS_FIELD_R(u32, object, 8);
    ds_ptr base     = DS_FIELD_R(ds_ptr, object, 0);
    base += (row << 28) >> 22;
    base += (column << 28) >> 26;
    return DS_FIELD_R(s32, base, 0x24);
}
