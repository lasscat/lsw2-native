/* Converted from lsw2-cpp (func_02072cf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FLAG_BIT_0x40 = 0x40,
    MODE_0        = 0,
    MODE_3        = 3,
};

/* Sets bit 0x40 in the dtcm flags word, resets the state, then queues
   func_0205ecc4 requests chosen by mode (0, 3 or other); finally stores the
   byte returned by virtual slot 0x1C of the DS_GLOBAL(ds_ptr, data_021092f4) object into
   data_021027f8+0x2A. */
void func_02072cf4(s32 mode) {
    u8 *flag = DS_PTR(u8, DS_ADDR(data_021079b8));
    *flag                                  = 0;
    DS_GLOBAL(s32, data_027e02a8) |= FLAG_BIT_0x40;
    game_save_set_flag((s32) DS_ADDR(data_02104d90), 0xB, 1);
    func_0208d218(DS_ADDR(data_02107950));
    if (mode == MODE_0) {
        game_state_request_transition(DS_ADDR(data_02102900), 0x28, 1, 0, 0, 0);
    } else if (mode != MODE_3) {
        game_state_request_transition(DS_ADDR(data_02102900), 0xF, 0, 0, 0, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x36, 1, mode, 0, 0);
    } else {
        *flag = 1;
        game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0x10, 9, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x29, 1, 0, 0, 0);
    }
    DS_FIELD_W(u8, DS_ADDR(data_021027f8), 0x2A,
               DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x1C,
                        u8 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)));
}
