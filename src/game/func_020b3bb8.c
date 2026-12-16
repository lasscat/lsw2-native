/* Converted from lsw2-cpp (func_020b3bb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b3bb8(void) {
    func_0205e624(DS_ADDR(data_0210daf4), 0, 0x20);
    DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 8, game_heap_alloc(0x7A120, 3, 4));
    DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 0x18, 0);
    DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 0x1C, 0x7A120);
    DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 0x20, 0);
    DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 0, 0);
}
