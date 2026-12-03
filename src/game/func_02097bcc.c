/* Converted from lsw2-cpp (func_02097bcc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02097bcc(ds_ptr arg0) {
    func_020977f8();
    if (DS_FIELD_R(u8, arg0, 0x3D) != 0) {
        return;
    }
    func_02097bfc(DS_FIELD_R(u8, arg0, 0x3B), DS_FIELD_R(u8, arg0, 0x3C), DS_FIELD_R(u8, arg0, 0x1E), 1);
}
