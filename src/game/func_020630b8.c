/* Converted from lsw2-cpp (func_020630b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 data[12];} Slot;
void game_save_refresh_slot_record(s32 arg0) {
    u32 slot_va = (u32)DS_ADDR(data_02104388) + (u32)arg0 * (u32)sizeof(Slot);
    if (DS_FIELD_R(u8, DS_ADDR(data_021043ac), (u32)arg0) != 0) {
        /* Rewind the streaming writer to the start of the shared buffer and
         * drop the partial byte, then copy the buffer into the slot. */
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x50, DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x20));
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x54, 0);
        game_save_stream_read((s32)slot_va, (s32)sizeof(Slot));
    } else {
        func_0205e624((ds_ptr)slot_va, 0, (u32)sizeof(Slot));
    }
}
