/* Converted from lsw2-cpp (func_02086254) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02086254 (36 bytes).
 * Names and types are inferred from the binary.
 */
void func_02086254(ds_ptr object) {
    u32 index = 1;
    do {
        DS_FIELD_W(u8, object, 0x4524 + index, 0);
        ++index;
    } while (index < 0x39);
}
