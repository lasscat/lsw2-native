/* Converted from lsw2-cpp (func_02060204) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02060204 (32 bytes).
 * Names and types are inferred from the binary.
 */
void func_02060204(s32 unused, u32 index, u16 first, u16 second) {
    u32 byte_offset                        = index << 5;
    *DS_PTR(u16, DS_ADDR(data_021029fa) + byte_offset) = second;
    *DS_PTR(u16, DS_ADDR(data_021029fc) + byte_offset) = first;
}
