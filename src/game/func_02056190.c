/* Converted from lsw2-cpp (func_02056190) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* A 12-byte vector of 4.12 fixed point coordinates. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad_000[0xB0];
    Vec3 pos;} UnkObject;

void func_02056190(s32 arg0, s32 arg1) {
    u8 *keys = DS_PTR(u8, arg1);
    s32 obj;
    Vec3 *slot;
    Vec3 *pos;
    u8 index;

    obj = func_02067080(arg0, keys[1], keys[2]);
    if (obj == 0) {
        return;
    }
    index = keys[0];
    pos   = &DS_PTR(UnkObject, obj)->pos;
    slot  = DS_PTR(Vec3, DS_ADDR(data_021090d4) + (u32)index * 12);
    if (slot == pos) {
        return;
    }
    slot->x = pos->x;
    slot->y = pos->y;
    slot->z = pos->z;
}
