/* Converted from lsw2-cpp (func_020595a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020595a8(s32 arg0, ds_ptr arg1) {
    s32 arr[3];
    s32 v0;
    s32 v1;
    s32 v2;
    void *obj;
    s32 *pa;
    s32 var_r1;

    obj = func_02067080(arg0, DS_FIELD_R(u8, arg1, 6), DS_FIELD_R(u8, arg1, 7));
    if (obj == NULL) {
        return;
    }
    v2    = DS_FIELD_R(s16, arg1, 4);
    v1    = DS_FIELD_R(s16, arg1, 2);
    v0    = DS_FIELD_R(s16, arg1, 0);
    pa    = arr;
    pa[0] = v0;
    pa[1] = v1;
    pa[2] = v2;
    if ((DS_FIELD_R(s32, obj, 0xBC) != v0) || (DS_FIELD_R(s32, obj, 0xC0) != v1) || (DS_FIELD_R(s32, obj, 0xC4) != v2)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        if ((void *) ((char *) obj + 0xBC) != (void *) pa) {
            DS_FIELD_W(s32, obj, 0xBC, pa[0]);
            DS_FIELD_W(s32, obj, 0xC0, pa[1]);
            DS_FIELD_W(s32, obj, 0xC4, pa[2]);
        }
        DS_FIELD_W(u8, obj, 0xD1, 1);
    }
    if (!(DS_FIELD_R(s32, obj, 8) & 0x100000)) {
        return;
    }
    func_02010b7c(obj, 1);
}
