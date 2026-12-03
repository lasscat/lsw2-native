/* Converted from lsw2-cpp (func_020574c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_020574c4(s32 arg0, ds_ptr arg1_va) {
    s16 *arg1 = (arg1_va != 0u) ? DS_PTR(s16, arg1_va) : NULL;
    Vec3 scaled, position;
    void *global;

    func_020a99bc(func_020aaeb4(), 4);
    scaled.x = arg1[0] << 12;
    scaled.y = arg1[1] << 12;
    scaled.z = arg1[2] << 12;
    position = scaled;
    global   = func_020aaeb4();
    if ((void *) ((s8 *) global + 0x264) != (void *) &position) {
        DS_FIELD_W(s32, global, 0x264, position.x);
        DS_FIELD_W(s32, global, 0x268, position.y);
        DS_FIELD_W(s32, global, 0x26c, position.z);
    }
}
