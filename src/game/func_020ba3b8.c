/* Converted from lsw2-cpp (func_020ba3b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ba3b8(ds_ptr in_va, ds_ptr out_va, u32 count, ds_ptr coeff_va, ds_ptr state_va) {
    s8 *in = (in_va != 0u) ? DS_PTR(s8, in_va) : NULL;
    s8 *out = (out_va != 0u) ? DS_PTR(s8, out_va) : NULL;
    s16 *coeff = (coeff_va != 0u) ? DS_PTR(s16, coeff_va) : NULL;
    s8 *state = (state_va != 0u) ? DS_PTR(s8, state_va) : NULL;
    s8 ins[3]  = {0, 0, 0};
    s8 outs[2] = {0, 0};
    u32 i;
    s8 s;
    s8 a;
    s8 b;
    s32 acc;
    s8 v;
    if (state != 0) {
        ins[0]  = state[2];
        ins[1]  = state[1];
        ins[2]  = state[0];
        outs[0] = state[4];
        outs[1] = state[3];
    }
    for (i = 0; i < count; i++) {
        s      = in[i];
        a      = ins[1];
        b      = ins[0];
        ins[2] = a;
        ins[1] = b;
        ins[0] = s;
        acc    = coeff[0] * ins[0];
        acc += coeff[1] * b;
        acc += coeff[2] * a;
        acc += coeff[3] * outs[0];
        acc += coeff[4] * outs[1];
        acc >>= 14;
        if (acc >= 128) {
            acc = 127;
        } else if (acc < -128) {
            acc = -128;
        }
        v       = (s8) acc;
        out[i]  = v;
        outs[1] = outs[0];
        outs[0] = v;
    }
}
