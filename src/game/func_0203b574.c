/* Converted from lsw2-cpp (func_0203b574) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Declaration-only partial interface of the entity class: the observed
 * vtable slots are preserved, no method is defined here (no vtable data). */
/* Lowered decl-only C++ vtable class Entity34 to DS_VCALL */

/* One-word aggregate.  The callee (func_0209f948) reloads its second
 * argument from the incoming register save area, so that argument is a
 * by-value aggregate, not a plain scalar. */
typedef struct {
    s32 v;} UnkVal;

#define ENT(o) (*(ds_ptr *) ((s8 *) (o) + 4))

void func_0203b574(ds_ptr self, s32 arg1) {
    ds_ptr e = ENT(self);
    u16 v       = DS_FIELD_R(u16, e, 0x180);
    if ((v == 0x11) && (arg1 != 0)) {
        return;
    }
    if ((v == DS_FIELD_R(u32, self, 0x1c)) && (arg1 == 0)) {
        return;
    }
    UnkVal sp4;
    s32 *p = DS_FIELD_R(ds_ptr, e, 0x148);
    if (p) {
        sp4.v = *p;
    } else {
        sp4.v = 0;
    }
    if (arg1 != 0) {
        void *q = DS_FIELD_R(ds_ptr, e, 0xe0);
        if (q != 0) {
            func_02064fa0(q);
        }
    }
    ENT(self)->unknown30(arg1 != 0 ? 0x11 : (s32) DS_FIELD_R(u32, self, 0x1c), 0);
    if (arg1 == 0) {
        ds_ptr e2 = ENT(self);
        func_020ab40c((void *) ((u8 *) e2 + 0xd8), func_0201ca1c(DS_FIELD_R(u16, e2, 0x180)));
        s32 sp8[3];
        func_0201c7a0(sp8, (s32) (self + 0x24));
        func_020ab574((void *) ((u8 *) ENT(self) + 0xd8), sp8, 1);
    }
    ENT(self)->unknown34(1);
    ENT(self)->action(0x19, 0, 1, 0);
    func_0209f948((void *) ((u8 *) ENT(self) + 0xd4), sp4);
}
