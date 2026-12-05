/* Converted from lsw2-cpp (func_02088f00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02088f00(ds_ptr self) {
    u16 count = 0;
    ds_ptr node;

    DS_UNUSED(self);

    node = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 4);
    if (node == 0) {
        return 0;
    }
    do {
        ds_ptr obj = DS_FIELD_R(ds_ptr, node, 0);
        node = DS_FIELD_R(ds_ptr, node, 4);
        if ((DS_FIELD_R(s32, obj, 0x28) & 1) != 1) {
            count += 1u;
        }
    } while (node != 0);
    return (s32)count;
}
