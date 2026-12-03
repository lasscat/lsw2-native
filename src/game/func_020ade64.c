/* Converted from lsw2-cpp (func_020ade64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Returns 0 on failure and a non-zero result on success (the caller at
 * 0x020ad438 normalises the result with "cmp r0,#0 / moveq / movne").
 *
 * The pointer return type is deliberate: with an integer return type mwccarm
 * folds the last "if (x == 0) return 0; return 1;" into a boolean and emits
 * the value as "movne r0,#1 / moveq r0,#0", while the game code keeps the
 * "== 0" test and emits "moveq r0,#0 / movne r0,#1". */
ds_ptr func_020ade64(void) {
    s32 temp_r0;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x2e);
    temp_r0                                = WM_Init(DS_ADDR(data_0210cb80), 2);
    if (temp_r0 != 0) {
        func_020ad8b4();
        return 0;
    }
    func_020ad7a4(3);
    if (func_020adec8() == 0) {
        return 0;
    }
    if (func_020adf74() == 0) {
        return 0;
    }
    return (void *) 1;
}
