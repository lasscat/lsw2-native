/* Converted from lsw2-cpp (func_0205f520) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_state_render_slot(s32 arg0, s32 arg1) {
    DS_GLOBAL(s32, data_027e02a4) = arg1;
    game_world_step_object_list((arg1 * 0x38) + DS_ADDR(data_021019f4));
    func_020636d4(arg1);
    func_02053d50(DS_ADDR(data_02101b78) + ((u32)arg1 << 5));
    func_02055c78(arg1);
    func_02060c18(arg1);
}
