/* Converted from lsw2-cpp (func_02066634) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[8];
    u8 language : 7;
    u8 loaded : 1;
} Settings;

void func_02066634(s32 arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr info_va = ds_stack_alloc(0x50u);
    s32 cur;

    if (!DS_GLOBAL(Settings, data_02104364).loaded) {
        OS_GetOwnerInfo(info_va);
        arg0                                        = DS_FIELD_R(u8, DS_ADDR(data_020edda0), DS_FIELD_R(u8, info_va, 0));
        DS_GLOBAL(Settings, data_02104364).language = (u8) (arg0 & 0x7f);
        DS_GLOBAL(Settings, data_02104364).loaded   = 1;
    }
    if (arg0 >= 1) {
        arg0 = 0;
    }
    cur = DS_FIELD_R(u8, DS_ADDR(data_02104914), 0);
    if (cur != arg0) {
        if (cur != 1) {
            func_0205ab6c(DS_FIELD_R(u16, DS_ADDR(data_020edca0), (u32) cur * 2u));
        }
        func_0205ccf8(func_0205ab1c(DS_FIELD_R(u16, DS_ADDR(data_020edca0), (u32) arg0 * 2u)));
        DS_FIELD_W(u8, DS_ADDR(data_02104914), 0, (u8) arg0);
    }
    DS_FIELD_W(u8, DS_ADDR(data_02104914), 1, 0x2cu);
    ds_stack_restore(sp_mark);
}
