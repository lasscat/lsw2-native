/* Converted from lsw2-cpp (func_02039e5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Clear linked behavior state, mark its actor/object flags, and dispatch an
 * indexed shared action. */
void func_02039e5c(s32 behavior) {
    u8 actionIndex;
    ds_ptr actor;
    ds_ptr actor_2;
    ds_ptr linkedObject;

    actor                                                      = DS_FIELD_R(ds_ptr, behavior, 4);
    DS_FIELD_W(s32, actor, 8, (s32) (DS_FIELD_R(s32, actor, 8) | 0x200));
    actor_2                                                    = DS_FIELD_R(ds_ptr, behavior, 4);
    DS_FIELD_W(s32, actor_2, 8, (s32) (DS_FIELD_R(s32, actor_2, 8) | 0x20));
    linkedObject                                               = DS_FIELD_R(ds_ptr, behavior, 0x1C);
    DS_FIELD_W(s32, linkedObject, 8, (s32) (DS_FIELD_R(s32, linkedObject, 8) | 2));
    DS_FIELD_W(ds_ptr, behavior, 0x1C, 0u);
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, behavior, 4), 0x6BA, 0);
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, behavior, 4), 0x1AD, 0);
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, behavior, 0x10), 0x1AD, 0);
    actionIndex                                                = DS_FIELD_R(u8, behavior, 0x6C);
    if (actionIndex != 0) {
        func_020675d8(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28u,
                      (s32) actionIndex);
    }
    DS_FIELD_W(u8, behavior, 0xC, (u8) (DS_FIELD_R(u8, behavior, 0xC) | 1));
}
