/* Converted from lsw2-cpp (func_02062890) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02062890(ds_ptr arg0) {
    s32 var_r4;
    u8 temp_r0;
    void *node;
    void *temp_r6;
    ds_ptr var_r7;

    var_r7 = arg0;
    var_r4 = 0;
    do {
        node = DS_FIELD_R(ds_ptr, var_r7, 4);
        if (node != NULL) {
            do {
                temp_r6 = DS_FIELD_R(ds_ptr, node, 0);
                node    = DS_FIELD_R(ds_ptr, node, 4);
                temp_r0 = DS_FIELD_R(u8, temp_r6, 5);
                if ((temp_r0 != 1) && (temp_r0 != 3)) {

                } else if (temp_r6 != NULL) {
                    func_02062718(temp_r6);
                    func_0205e84c(temp_r6);
                }
            } while (node != NULL);
        }
        var_r4 += 1;
        var_r7 += 0x38;
    } while (var_r4 < 2);
}
