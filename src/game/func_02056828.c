/* Converted from lsw2-cpp (func_02056828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slots are declared.
// Declarations only: the original vtable (DS_ADDR(data_020ff2b4)) remains in the ROM data.
typedef struct Effect {
    ds_ptr vtable;
    ds_ptr field04;
    s32 field08;
    s16 field0c;
    s16 field0e;} Effect;

void func_02056828(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    void *entity = func_02067080(arg0, arg1[2], arg1[3]);
    if (entity == 0) {
        return;
    }
    ds_ptr effect = (ds_ptr)func_0205e80c(sizeof(Effect), 3, 4);
    if (effect != 0) {
        // The class vtable lives in the ROM data; store its address.
        *(void **) effect = (void *) DS_ADDR(data_020ff2b4);
    }
    DS_VCALL(effect, 0x04u, void (*)(ds_ptr), effect);
    effect->field0c = *(u16 *) arg1;
    effect->field04 = entity;
    effect->field0e = arg1[4];
    func_0207f56c(*(void **) ((u8 *) DS_ADDR(data_02106d90) + 0xad8), effect);
}
