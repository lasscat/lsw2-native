/* Converted from lsw2-cpp (func_0201c778) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201c778 (40 bytes).
 * Names and types are inferred from the binary.
 */
void func_0201c778(ds_ptr values_va) {
    u16 *values = (values_va != 0u) ? DS_PTR(u16, values_va) : NULL;
    u32 index = 0;
    values[0] = 0;
    do {
        values[index + 1] = 0xffff;
        ++index;
    } while (index < 4);
}
