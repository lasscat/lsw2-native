/* Converted from lsw2-cpp (func_020aeda0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aeda0 (40 bytes).
 * Names and types are inferred from the binary.
 */
void func_020aeda0(ds_ptr arg0) {
    const u16 result = DS_FIELD_R(u16, arg0, 2);
    if (result != 0) {
        func_020ad8b4(result);
        return;
    }
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0xF);
}
