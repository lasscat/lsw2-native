/* Converted from lsw2-cpp (func_02076a7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The sprite/palette object, output buffer and pair are local scratch buffers
 * whose addresses are handed to the UI helpers as 32-bit DS pointers. */
void func_02076a7c(ds_ptr self) {
    ds_ptr mark;
    ds_ptr obj_va;
    ds_ptr out_va;
    ds_ptr pair_va;

    mark = ds_stack_mark();
    obj_va = ds_stack_alloc(8);
    out_va = ds_stack_alloc(8);
    pair_va = ds_stack_alloc(4);

    func_020534e0(obj_va);
    func_020534f4(obj_va, 0, 1, DS_FIELD_R(u16, DS_ADDR(data_020ee258), 0));
    func_0205365c(obj_va, 0x30);

    DS_FIELD_W(s16, pair_va, 0, 0);
    DS_FIELD_W(s16, pair_va, 2, 0);
    func_02054c80(out_va, obj_va, 0x1398u, 0x100u, 0x31u, 0x30u,
                  0u, 0x10u, pair_va, (s32)0x1e200000u);

    func_0206653c(0, 3, 0, 5, 7, 7, 0);
    func_02065600(self + 0x54u, 4);
    func_02065658(self + 0x54u, obj_va);
    func_0206574c(self + 0x54u, 0, 0);
    DS_FIELD_W(u16, self, 0x84,
               (u16)func_02065be8(self + 0x54u, 0x10e, 0x80, 8,
                                  game_text_decode_string(0xb), 1));
    func_02076bc0(self, 0);
    ds_stack_restore(mark);
}
