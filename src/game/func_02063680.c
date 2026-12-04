/* Converted from lsw2-cpp (func_02063680) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02063680 (84 bytes).
 * Names and types are inferred from the binary.
 */
void func_02063680(void) {
    s32 j, i;
    ds_ptr p;

    func_0205e624(DS_ADDR(data_021043c4), 0, 0x64);
    p = DS_ADDR(data_021043c4);
    for (j = 0; j < 2; j++) {
        s8 *q;
        i = 0;
        q = DS_PTR(s8, p);
        do {
            *q = 3;
            q += 10;
            i += 1;
        } while (i < 5);
        p += 0x32;
    }
}
