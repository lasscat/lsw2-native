/* Converted from lsw2-cpp (func_0209be44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One halfword struct passed by value (see src/auto/func_020534f4.c). */
typedef struct {
    u16 v;} HalfWord;

void func_0209be44(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr v_va = ds_stack_alloc((u32) sizeof(s32));

    func_020ac278(DS_ADDR(data_027e0874), 4, 0);
    func_02053ee8(DS_ADDR(data_02101b78), 0, 0);
    func_02053f44(DS_ADDR(data_02101b78), 0x1000);
    DS_FIELD_W(s32, self, 0xb4, 0);
    func_0206d6cc(self + 0x64);
    func_0206d7fc(self + 0x64, 1);
    DS_FIELD_W(s32, self, 0xb0, 0);
    *DS_PTR(s32, v_va)           = 1;
    func_020534f4(self + 0x2c, 0, 0, DS_FIELD_R(u16, DS_ADDR(data_020f7720), 0));
    func_0205365c(self + 0x2c, 0);
    func_0209bef4(self, v_va);
    ds_stack_restore(mark);
}
