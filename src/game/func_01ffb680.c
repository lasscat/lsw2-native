/* Converted from lsw2-cpp (func_01ffb680) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Unk01ffb680 Unk01ffb680;

typedef struct Unk01ffb680 {
    u8 pad0[0x8];
    u32 flags;                              /* 0x8: bit 0x20 set by this handler */
    u8 padC[0x4];
    void (*callback)(Unk01ffb680 *self);    /* 0x10: optional, gets the record */} Unk01ffb680;

enum {
    HANDLER_FLAG = 0x20,
};

/*
 * Pointer-table handler (slot 1 of data_02101498, between func_01ffb658 and
 * NNSi_G3dFuncSbc_NODE): runs the record's optional callback, passing the
 * record itself, then sets flag bit 0x20 whether or not a callback was set.
 */
void func_01ffb680(ds_ptr arg0_va) {
    Unk01ffb680 *arg0 = (arg0_va != 0u) ? DS_PTR(Unk01ffb680, arg0_va) : NULL;
    if (arg0->callback != NULL) {
        arg0->callback(arg0);
    }
    arg0->flags |= HANDLER_FLAG;
}
