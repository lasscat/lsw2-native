/* Converted from lsw2-cpp (func_02054900) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02054900 has six arguments: the cursor is the by-value ds_ptr arg0;
 * arg4/arg5 arrive in the caller's outgoing argument area.  ARM advances the
 * cursor word in its home slot by 2 and passes the new value to func_020548c4,
 * while reading the halfword at the OLD cursor. */
void func_02054900(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    ds_ptr old = arg0;
    ds_ptr q   = (ds_ptr)((u32)arg0 + 2u);
    s32    base = func_02054168(arg1, arg5);
    s32    v   = arg3
        ? (s32)((u32)base + ((u32)arg2 << 6))
        : (s32)((u32)base + ((u32)arg2 << 5));
    u16    val = DS_FIELD_R(u16, old, 0);

    func_020548c4(arg4, (s32)q, v, (s32)val);
}
