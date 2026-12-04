/* Converted from lsw2-cpp (func_02010c54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02010c54 (24 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    u32 words[2];} TableEntry;
s32 func_02010c54(s32 index, s32 value) {
    return func_02010c0c(DS_ADDR(data_020eb7b8) + ((u32)index << 3), value);
}
