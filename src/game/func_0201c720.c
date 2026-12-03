/* Converted from lsw2-cpp (func_0201c720) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201c720 (40 bytes).
 * Names and types are inferred from the binary.
 */
void func_0201c720(ds_ptr object) {
    typedef void (*Method)(void *, s32);
    if (DS_FIELD_R(u8, object, 0xa4) == 0) {
        return;
    }
    DS_FIELD_W(u8, object, 0xa5, 0);
    DS_FIELD_R(Method, DS_FIELD_R(ds_ptr, object, 0), 0x2c)(object, 0);
}
