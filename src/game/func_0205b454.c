/* Converted from lsw2-cpp (func_0205b454) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205b454(s32 arg0, s16 arg1) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr sp4;
    s32 result;

    mark = ds_stack_mark();
    frame = ds_stack_alloc(8);
    DS_PTR(s16, frame + 0)[0] = arg1;
    func_0205af6c(frame + 4, arg0, frame + 0);
    sp4 = DS_FIELD_R(ds_ptr, frame, 4);
    result = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, sp4, 0x10), 4);
    ds_stack_restore(mark);
    return result;
}
