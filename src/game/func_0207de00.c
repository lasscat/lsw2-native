/* Converted from lsw2-cpp (func_0207de00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0207de00 (28 bytes).
 * Names and types are inferred from the binary.
 */
void func_0207de00(ds_ptr object) {
    if (--DS_FIELD_R(u8, object, 0x26) == 0) {
        DS_FIELD_W(s8, object, 0x27, DS_FIELD_R(s8, object, 0x25));
    }
}
