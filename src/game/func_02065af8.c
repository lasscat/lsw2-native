/* Converted from lsw2-cpp (func_02065af8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02065af8 (0x02065af8, 0xf0 bytes)
 *
 * Copies one formatted field of the input string into a local buffer and
 * hands it to func_02065be8().  The '@' escape is passed through to the
 * buffer, but only one character is counted against the remaining width
 * (the counter at *arg7).  Afterwards a newline and any spaces in front of
 * the next field are skipped.
 */

s32 func_02065af8(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, ds_ptr arg5_va, s32 arg6, ds_ptr arg7_va) {
    ds_ptr *arg5 = (arg5_va != 0u) ? DS_PTR(ds_ptr, arg5_va) : NULL;
    s32 *arg7 = (arg7_va != 0u) ? DS_PTR(s32, arg7_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr buf_va = ds_stack_alloc(96u);
    ds_ptr p;
    ds_ptr end;
    u8 *d;
    u8 c;
    s32 ret = arg1;

    end = func_020658e4(arg0, *arg5, arg4);
    if (end != 0u) {
        p = *arg5;
        d = DS_PTR(u8, buf_va);
        while (p != end && *arg7 != 0) {
            c = DS_FIELD_R(u8, p, 0u);
            if (c == '@') {
                p += 1u;
                *d++ = c;
            }
            *d++ = DS_FIELD_R(u8, p, 0u);
            p += 1u;
            *arg7 = *arg7 - 1;
        }
        *d = 0;
        *arg5 = p;
        ret = func_02065be8(arg0, arg1, arg2, arg3, buf_va, arg6);
        if (DS_FIELD_R(u8, *arg5, 0u) == '\n') {
            *arg5 = *arg5 + 1u;
        }
        while (DS_FIELD_R(u8, *arg5, 0u) == ' ') {
            *arg5 = *arg5 + 1u;
        }
    }
    ds_stack_restore(sp_mark);
    return ret;
}
