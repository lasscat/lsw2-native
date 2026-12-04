/* Converted from lsw2-cpp (func_020561e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_020561e8(s32 arg0, s32 arg1) {
    u8 *keys = DS_PTR(u8, arg1);
    s32 obj;
    Vec3 *slot;
    s32 flag;
    u32 slot_va;

    obj = func_02067080(arg0, keys[1], keys[2]);
    if (obj == 0) {
        return;
    }
    slot_va = (u32)DS_ADDR(data_021090d4) + (u32)keys[0] * 12;
    slot = DS_PTR(Vec3, slot_va);
    if (DS_FIELD_R(s32, obj, 0xb0) != slot->x || DS_FIELD_R(s32, obj, 0xb4) != slot->y ||
        DS_FIELD_R(s32, obj, 0xb8) != slot->z) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag != 0) {
        if ((u32)obj + 0xb0 != slot_va) {
            DS_FIELD_W(s32, obj, 0xb0, slot->x);
            DS_FIELD_W(s32, obj, 0xb4, slot->y);
            DS_FIELD_W(s32, obj, 0xb8, slot->z);
        }
        DS_FIELD_W(u8, obj, 0xd1, 1);
    }
}
