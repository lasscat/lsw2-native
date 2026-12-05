/* Converted from lsw2-cpp (func_0205aa8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205aa8c(void) {
    FS_Init(3);
    u32 table_size = FS_TryLoadTable(0, 0);
    FS_TryLoadTable(DS_ADDR(data_02102714), table_size);
    DS_FIELD_W(s8, DS_ADDR(data_027e0340), 0x49, 0);
    DS_FIELD_W(s8, DS_ADDR(data_027e0340), 0x48, 0);
    func_0205aad4();
    func_0205aff0();
}
