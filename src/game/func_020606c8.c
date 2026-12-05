/* Converted from lsw2-cpp (func_020606c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020606c8(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0xC34) == 0) {
        return;
    }
    func_020cf27c(arg0 + 0x24, DS_FIELD_R(ds_ptr, DS_ADDR(data_027e0390), 0), 0xC00);
    MIi_CpuCopy32(arg0 + 0x24, DS_FIELD_R(ds_ptr, DS_ADDR(data_027e038c), 0), 0x10);
}
