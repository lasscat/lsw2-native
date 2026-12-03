/* Converted from lsw2-cpp (func_02010aa4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Unk02010aa4 {
    u8 unk_00[0x8c];
    s32 unk_8c;
    u8 unk_90[0x148 - 0x90];
    ds_ptr unk_148;
    u8 unk_14c[0x190 - 0x14c];
    ds_ptr unk_190;} Unk02010aa4;

void func_02010aa4(ds_ptr self_va) {
    Unk02010aa4 *self = (self_va != 0u) ? DS_PTR(Unk02010aa4, self_va) : NULL;
    s32 *p;
    s32 v;
    s32 *vp;

    func_02017d24(self);
    vp = &v;
    p  = self->unk_148;
    if (p) {
        v = *p;
    } else {
        v = 0;
    }
    func_0205c774(self->unk_190, self, &self->unk_8c, *vp >> 12);
}
