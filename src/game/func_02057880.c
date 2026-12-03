/* Converted from lsw2-cpp (func_02057880) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_02057880(s32 arg0, ds_ptr arg1_va) {
    s16 *arg1 = (arg1_va != 0u) ? DS_PTR(s16, arg1_va) : NULL;
    Vec3 scaled = {arg1[0] << 12, arg1[1] << 12, arg1[2] << 12};
    Vec3 pos    = scaled;
    void *g     = func_020aaeb4();
    if ((s8 *) g + 0x2bc != (s8 *) &pos) {
        DS_FIELD_W(s32, g, 0x2bc, pos.x);
        DS_FIELD_W(s32, g, 0x2c0, pos.y);
        DS_FIELD_W(s32, g, 0x2c4, pos.z);
    }
}
