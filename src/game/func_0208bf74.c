/* Converted from lsw2-cpp (func_0208bf74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x54];
    ds_ptr unk54[4];
    ds_ptr unk64[2];
    u8 pad6C[0xC];
    u32 unk78;} S;

void func_0208bf74(ds_ptr arg0_va) {
    S *arg0 = (arg0_va != 0u) ? DS_PTR(S, arg0_va) : NULL;
    s32 i;

    for (i = 0; i < 4; i++) {
        void *p = arg0->unk54[i];
        if (p != NULL) {
            DS_FIELD_R(s32, p, 8) &= ~1;
        }
    }
    for (i = 0; i < 2; i++) {
        void *p = arg0->unk64[i];
        if (p != NULL) {
            DS_FIELD_R(s32, p, 8) &= ~1;
        }
    }
    func_0208c588((s32) ((u8 *) arg0 + 0x40), 0, (s32) ((u8 *) arg0 + 8));
    arg0->unk78 |= 4;
}
