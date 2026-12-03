/* Converted from lsw2-cpp (func_02074034) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Element to DS_VCALL */

typedef struct Obj74034 {
    u8 pad00[0x38];
    ds_ptr field38;
    ds_ptr field3c;
    u8 pad40[0x58];
    ds_ptr element[2]; // 0x98.} Obj74034;

void func_02074034(ds_ptr self_va) {
    Obj74034 *self = (self_va != 0u) ? DS_PTR(Obj74034, self_va) : NULL;
    func_0205eb98();
    func_020aaeb4();
    func_020aa048();
    func_02053f80(DS_ADDR(data_02101b78));
    func_02053f80(DS_ADDR(data_02101b98));
    func_02055c48(1);
    for (u32 i = 0; i < 2; i++) {
        ds_ptr e = self->element[i];
        if (e != 0) {
            if (e != 0) {
                DS_VCALL(e, 0x04u, void (*)(ds_ptr), e);
            }
            self->element[i] = 0;
        }
    }
    func_020ac278(DS_ADDR(data_027e0874), 4, 0);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    void *p = self->field38;
    if (p != 0) {
        func_0206d5a8((s32) p);
        func_0205e84c(p);
    }
    p = self->field3c;
    if (p == 0) {
        return;
    }
    func_0206d5a8((s32) p);
    func_0205e84c(p);
}
