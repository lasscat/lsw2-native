/* Converted from lsw2-cpp (func_020a0440) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The second argument is a 4-byte value passed by value; the register save
 * area is where the compiler reads it back from. */
typedef struct {
    s32 v;} UnkVal;

void game_camera_update(ds_ptr arg0, s32 arg1, u8 arg2) {
    game_camera_step_mode(arg0, arg1, arg2);
    func_020a9158(arg0);
    DS_FIELD_R(s32, arg0, 0x200) += 1;
}
