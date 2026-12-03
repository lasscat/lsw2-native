/* Converted from lsw2-cpp (func_0205780c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_0205780c(s32 arg0, ds_ptr arg1_va) {
    s16 *arg1 = (arg1_va != 0u) ? DS_PTR(s16, arg1_va) : NULL;
    Vec3 t;
    Vec3 u;
    s32 *g;

    t.x = arg1[0] << 12;
    t.y = arg1[1] << 12;
    t.z = arg1[2] << 12;
    u   = t;
    g   = func_020aaeb4();
    if ((s32 *) ((u8 *) g + 0x2b0) != (s32 *) &u) {
        DS_FIELD_W(s32, g, 0x2b0, u.x);
        DS_FIELD_W(s32, g, 0x2b4, u.y);
        DS_FIELD_W(s32, g, 0x2b8, u.z);
    }
}
