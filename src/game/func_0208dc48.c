/* Converted from lsw2-cpp (func_0208dc48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s16 func_0208dc48(u32 arg0) {
    if (arg0 <= 0x2CU) {
        return DS_FIELD_R(u16, DS_ADDR(data_020f2416), arg0 * 0x28u);
    }
    if ((arg0 >= 0x2DU) && (arg0 <= 0x6AU)) {
        return DS_FIELD_R(u16, DS_ADDR(data_020f3e6a), (arg0 - 0x2Du) * 0x2Cu);
    }
    if ((arg0 >= 0x6BU) && (arg0 <= 0xB0U)) {
        return DS_FIELD_R(u16, DS_ADDR(data_020f3492), (arg0 - 0x6Bu) * 0x24u);
    }
    if ((arg0 >= 0xB1U) && (arg0 <= 0xE7U)) {
        return DS_FIELD_R(u16, DS_ADDR(data_020f2b1e), (arg0 - 0xB1u) * 0x2Cu);
    }
    if ((arg0 >= 0xE8U) && (arg0 <= 0xF9U)) {
        return DS_FIELD_R(u16, DS_ADDR(data_020f2146), (arg0 - 0xE8u) * 0x28u);
    }
    return -1;
}
