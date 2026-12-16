/* Converted from lsw2-cpp (func_02071024) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02071024 (304 bytes).
 *
 * Dispatches on the state word stored at self+0x8c.  State 0 refreshes the
 * scene, state 10 reconfigures the render lists, states 11..13 select the
 * individual sub modes.  The state word is read into r1 because the pointer
 * to self is still needed by the func_02071268 call of the state 0 branch.
 */
void func_02071024(ds_ptr arg0) {
    switch (DS_FIELD_R(s32, arg0, 0x8c)) {
        case 0:
            func_02071268(arg0);
            break;
        case 11:
            func_0207281c();
            game_state_request_transition(DS_ADDR(data_02102900), 0x21, 1, 0, 0, 1);
            break;
        case 12:
            game_state_request_transition(DS_ADDR(data_02102900), 0x24, 1, 0, 0, 2);
            break;
        case 13:
            game_state_request_transition(DS_ADDR(data_02102900), 0x22, 1, 0, 0, 0);
            break;
        case 10:
            if ((DS_GLOBAL(s32, data_02102900) ? DS_FIELD_R(s32, DS_GLOBAL(s32, data_02102900), 4) : 0) != 4) {
                game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 4, 9, 0);
            }
            func_02087044(DS_ADDR(data_02104d90));
            game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            break;
    }
}
