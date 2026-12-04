/* Converted from lsw2-cpp (func_020a99bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 index;
    u8 value;
    u8 unused[0x1a];} Unk_020a99bc;

void func_020a99bc(ds_ptr arg0, u8 arg1) {
    Unk_020a99bc payload;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        payload.value = arg1;
        payload.index = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
        func_020b04f0(DS_ADDR(data_0210794c), 0x39, ds_host_to_va(&payload), 0xFF);
    } else {
        DS_FIELD_W(u8, arg0 + DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A), 0x208, arg1);
    }
}
