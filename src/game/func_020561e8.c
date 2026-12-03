/* Converted from lsw2-cpp (func_020561e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_020561e8(s32 arg0, s32 arg1) {
    u8 *keys = (u8 *) arg1;
    s32 obj;
    Vec3 *slot;
    s32 flag;

    obj = func_02067080(arg0, keys[1], keys[2]);
    if (obj == 0) {
        return;
    }
    slot = DS_ADDR(data_021090d4)[keys[0]];
    if (DS_FIELD_R(s32, obj, 0xb0) != slot->x || DS_FIELD_R(s32, obj, 0xb4) != slot->y ||
        DS_FIELD_R(s32, obj, 0xb8) != slot->z) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag != 0) {
        if ((s32 *) ((u8 *) obj + 0xb0) != (s32 *) slot) {
            DS_FIELD_W(s32, obj, 0xb0, slot->x);
            DS_FIELD_W(s32, obj, 0xb4, slot->y);
            DS_FIELD_W(s32, obj, 0xb8, slot->z);
        }
        DS_FIELD_W(u8, obj, 0xd1, 1);
    }
}
