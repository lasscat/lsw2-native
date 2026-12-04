/* Converted from lsw2-cpp (func_02064e64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Clears the 32-word "state" block of DS_ADDR(data_021045fc) and merges it into the
   matching 32-word block of DS_ADDR(data_021044fc) (one block per index, 0x80 bytes). */
void func_02064e64(s32 arg0) {
    ds_ptr flags = DS_ADDR(data_021044fc) + ((u32)arg0 << 7);
    ds_ptr state = DS_ADDR(data_021045fc) + ((u32)arg0 << 7);
    u32 i;

    for (i = 0; i < 32; i++) {
        s32 state_v = DS_FIELD_R(s32, state, ((u32)i << 2));
        s32 flags_v = DS_FIELD_R(s32, flags, ((u32)i << 2));

        DS_FIELD_W(s32, state, ((u32)i << 2), -1);
        DS_FIELD_W(s32, flags, ((u32)i << 2), flags_v & state_v);
    }
}
