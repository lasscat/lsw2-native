/* Converted from lsw2-cpp (func_02006b24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02006b24 (32 bytes).
 * Names and types are inferred from the binary.
 */
void func_02006b24(ds_ptr object) {
    s32 index = 0;
    do {
        DS_FIELD_W(s32, object, 0x6d0 + index * 4, -1);
        ++index;
    } while (index < 5);
}
