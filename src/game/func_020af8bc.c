/* Converted from lsw2-cpp (func_020af8bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020af8bc(ds_ptr arg0) {
    ds_ptr stack_mark;
    ds_ptr buf;
    ds_ptr p;
    ds_ptr mem;
    u32 len;
    s32 ret = 0;

    stack_mark = ds_stack_mark();
    buf = ds_stack_alloc(0x48);

    if (DS_FIELD_R(ds_ptr, arg0, 0) == 0) {
        p = 0;
    } else {
        func_020d2898(buf);
        if (FS_OpenFile(buf, DS_FIELD_R(ds_ptr, arg0, 0)) == 0) {
            ds_stack_restore(stack_mark);
            return 0;
        }
        p = buf;
    }
    len = MB_GetSegmentLength(p);
    if (len != 0) {
        if (len > 0x80000) {
            len = 0x80000;
        }
        mem = func_0205e838(len);
        DS_GLOBAL(s32, data_0210da80) = (s32)mem;
        if (mem != 0) {
            if (func_020d9da4(p, mem, len) != 0) {
                if (MB_RegisterFile(arg0, (ds_ptr)DS_GLOBAL(s32, data_0210da80)) != 0) {
                    ret = 1;
                }
            }
            if (ret == 0) {
                func_0205e860(DS_GLOBAL(s32, data_0210da80));
                DS_GLOBAL(s32, data_0210da80) = 0;
            }
        }
    }
    if (p == buf) {
        func_020d2bc0(buf);
    }
    ds_stack_restore(stack_mark);
    return ret;
}
