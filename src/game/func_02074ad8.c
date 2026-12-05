/* Converted from lsw2-cpp (func_02074ad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
} Byte4;

typedef union {
    Byte4 b;
    s32 v;
} Byte4Bits;

typedef struct {
    s16 f00;
    s16 f02;
} ShortPair;

typedef struct {
    u8 f00[8];
} Byte8;

void func_02074ad8(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(8u);
    ds_ptr pair_va = ds_stack_alloc((u32)sizeof(ShortPair));
    ShortPair *pair = DS_PTR(ShortPair, pair_va);
    Byte4Bits bytes;

    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_020534f4(self + 0x30, 1, 3, DS_FIELD_R(u16, DS_ADDR(data_020ee02c), 0x0));

    bytes.b.f00 = 0;
    bytes.b.f01 = 0;
    bytes.b.f02 = 0;
    bytes.b.f03 = 0;
    pair->f00   = 0;
    pair->f02   = 0;
    func_02054c80(out_va, self + 0x30, 0x1398, 0x100, 1, 0x10, 0, 0x10, pair_va, bytes.v);

    func_020534f4(self + 0x28, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020ee02c), 0x2));
    func_0205365c(self + 0x28, 0);
    func_02065600(self + 0x38, 2);
    func_02065658(self + 0x38, self + 0x28);
    func_0206574c(self + 0x38, 0, -1);
    func_0206653c(1, 6, 5, 7, 7, 7, 0);
    ds_stack_restore(mark);
}
