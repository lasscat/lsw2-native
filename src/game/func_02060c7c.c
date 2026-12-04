/* Converted from lsw2-cpp (func_02060c7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02060c7c (84 bytes).
 * Names and types are inferred from the binary.
 */
void func_02060c7c(void) {
    s32 outer;
    u32 inner;
    ds_ptr base;

    func_0205e624(DS_ADDR(data_021041bc), 0, 0x108);
    base = DS_ADDR(data_021041bc);
    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner < 0x10; inner++) {
            DS_FIELD_W(u8, base, ((u32)inner << 3) + 4u, 0xFF);
        }
        base += 0x84u;
    }
}
