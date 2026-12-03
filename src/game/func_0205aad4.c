/* Converted from lsw2-cpp (func_0205aad4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205aad4(void) {
    func_020d2898(DS_ADDR(data_027e0340));
    DS_FIELD_W(s8, DS_ADDR(data_027e0340), 0x49, 1);
    if (FS_OpenFile(DS_ADDR(data_027e0340), DS_ADDR(data_020fe554)) != 0) {
        DS_FIELD_W(s8, DS_ADDR(data_027e0340), 0x48, 1);
    }
    DS_FIELD_W(s8, DS_ADDR(data_027e0340), 0x49, 0);
}
