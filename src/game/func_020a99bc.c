/* Converted from lsw2-cpp (func_020a99bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 index;
    u8 value;
    u8 unused[0x1a];} Unk_020a99bc;

void func_020a99bc(ds_ptr arg0, u8 arg1) {
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        ds_ptr mark       = ds_stack_mark();
        ds_ptr payload_va = ds_stack_alloc((u32) sizeof(Unk_020a99bc));
        Unk_020a99bc *p   = DS_PTR(Unk_020a99bc, payload_va);
        p->value = arg1;
        p->index = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
        func_020b04f0(DS_ADDR(data_0210794c), 0x39, payload_va, 0xFF);
        ds_stack_restore(mark);
    } else {
        DS_FIELD_W(u8, arg0 + DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A), 0x208, arg1);
    }
}
