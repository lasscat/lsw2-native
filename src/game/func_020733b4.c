/* Converted from lsw2-cpp (func_020733b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Resets the resource state on the screen object, tries to set up the
 * 0x2A6C-byte component, and falls back to the shared resource on failure. */
void func_020733b4(ds_ptr screen) {
    s32 setup_result;
    ds_ptr chain;
    ds_ptr vtable;
    ds_ptr fn;

    DS_FIELD_W(s32, screen, 0x98, 0);
    DS_FIELD_W(s8, screen, 0xE0AE, 0);
    DS_FIELD_W(s8, screen, 0xE0AF, 0);
    DS_FIELD_W(s8, screen, 0xE0A8, 0);
    DS_FIELD_W(s16, screen, 0xE0AA, 0);
    DS_FIELD_W(s16, screen, 0xE0AC, 0);
    DS_FIELD_W(ds_ptr, screen, 0xA0, 0);
    DS_FIELD_W(ds_ptr, screen, 0x9C, DS_ADDR(data_02104df4));
    chain = DS_GLOBAL(ds_ptr, data_021092f4);
    vtable = DS_FIELD_R(ds_ptr, chain, 0x0);
    fn = DS_FIELD_R(ds_ptr, vtable, 0x1C);
    if (DS_ICALL(fn, s32 (*)(ds_ptr), chain) == 0) {
        func_02088b84(DS_ADDR(data_02104df4), game_world_get_level_id(DS_ADDR(data_0210930c)));
        DS_FIELD_W(s32, screen, 0xA4, 0x2A6C);
        DS_FIELD_W(ds_ptr, screen, 0xA0, func_0205e818(0x2A6C, 3, 4));
        setup_result                   = func_020cf708(DS_FIELD_R(ds_ptr, screen, 0x9C), DS_FIELD_R(s32, screen, 0xA4),
                                                        DS_FIELD_R(ds_ptr, screen, 0xA0), 4, screen + 0xA8);
        DS_FIELD_W(s32, screen, 0xA4, setup_result);
        if (setup_result == 0) {
            func_0205e860(DS_FIELD_R(ds_ptr, screen, 0xA0));
            DS_FIELD_W(ds_ptr, screen, 0xA0, DS_FIELD_R(ds_ptr, screen, 0x9C));
            DS_FIELD_W(s32, screen, 0xA4, 0x2A6C);
        }
    }
    game_state_request_transition(DS_ADDR(data_02102900), 0xF, 0, 0, 0, 0);
}
