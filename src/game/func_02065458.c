/* Converted from lsw2-cpp (func_02065458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02065458 (68 bytes).
 * Names and types are inferred from the binary.
 */
void func_02065458(void) {
    u16 *src;
    u32 i;
    u16 *dst;

    func_0205e624(DS_ADDR(data_021047fc), 0, 0x118);
    dst = DS_ADDR(data_021047fc);
    src = DS_ADDR(data_020edc78);
    i   = 0;
    for (; i < 5U; i++) {
        *dst = src[i * 4];
        dst  = (u16 *) ((s8 *) dst + 0x38);
    }
}
