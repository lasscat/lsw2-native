/* Converted from lsw2-cpp (func_0208d5dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
    u8 fC;
    u8 fD;
    u8 fE;} S;

void func_0208d5dc(ds_ptr arg0_va) {
    S *arg0 = (arg0_va != 0u) ? DS_PTR(S, arg0_va) : NULL;
    u32 t;

    if (arg0->f8 != 3) {
        t = arg0->fE;
        if (t != 0) {
            t        = t - 1;
            arg0->fE = t;
            if (t & 0xFF) {
                return;
            }
            arg0->fE = arg0->fC;
            arg0->fD = arg0->fD + 1;
            if (arg0->fD >= DS_FIELD_R(u8, DS_ADDR(data_020ff494), (u32)arg0->f8 * 0x14)) {
                arg0->fD = 0;
            }
            func_0208d64c(arg0_va, arg0->fD);
        }
    }
}
