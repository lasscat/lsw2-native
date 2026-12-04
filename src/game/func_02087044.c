/* Converted from lsw2-cpp (func_02087044) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0xC];
    u32 f0C;
} G1;

typedef struct {
    u8 pad0[0x4C];
    ds_ptr arr[4];
} G2;

void func_02087044(ds_ptr self) {
    u32 i;
    DS_UNUSED(self);

    DS_GLOBAL(G1, data_02104d84).f0C &= ~1u;
    for (i = 0u; i < 4u; i++) {
        ds_ptr p = DS_GLOBAL(G2, data_0210930c).arr[i];
        if (p != 0u) {
            DS_FIELD_W(u8, p, 0x5D6, 0u);
        }
    }
}
