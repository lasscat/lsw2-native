/* Converted from lsw2-cpp (func_02060a2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02060a2c (76 bytes).
 * Names and types are inferred from the binary.
 */
void func_02060a2c(s32 arg0) {
    u32    idx = (u32)arg0 * 0x724u;
    u8     val = DS_FIELD_R(u8, DS_ADDR(data_02103a94), idx);

    if (val == 0) {
        return;
    }
    {
        ds_ptr p0 = (ds_ptr)((u32)DS_ADDR(data_02103374) + idx + 0x640u);
        ds_ptr p1 = (ds_ptr)(((u32)arg0 << 0xa) + 0x07000000u + 6u);
        func_02060a78(p0, p1, val, 8);
    }
}
