/* Converted from lsw2-cpp (func_020630b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 data[12];} Slot;
void func_020630b8(s32 arg0) {
    if (DS_ADDR(data_021043ac)[arg0] != 0) {
        /* Rewind the streaming writer to the start of the shared buffer and
         * drop the partial byte, then copy the buffer into the slot. */
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x50, DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x20));
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x54, 0);
        func_02063118(DS_ADDR(data_02104388)[arg0], sizeof(Slot));
    } else {
        func_0205e624(DS_ADDR(data_02104388)[arg0], 0, sizeof(Slot));
    }
}
