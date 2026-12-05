/* Converted from lsw2-cpp (func_0207d1dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    u8 f00[8];} Byte8;

void func_0207d1dc(ds_ptr self) {
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    ShortPair *pair;

    func_02053f80(DS_ADDR(data_02101b98));
    func_02053ee8(DS_ADDR(data_02101b98), 0, 1);
    func_02053f44(DS_ADDR(data_02101b98), 0x1100);
    DS_MMIO_W16(0x04000008u, DS_MMIO_R16(0x04000008u) & (~3));
    func_020534f4(self + 0x74, 1, 3, DS_PTR(u16, DS_ADDR(data_020eff08))[2]);
    func_0205365c(self + 0x74, 0);
    mark    = ds_stack_mark();
    out_va  = ds_stack_alloc((u32) sizeof(Byte8));
    pair_va = ds_stack_alloc((u32) sizeof(ShortPair));
    pair    = DS_PTR(ShortPair, pair_va);
    pair->f00 = 0;
    pair->f02 = 0;
    func_02054c80(out_va, self + 0x74, 0x10e0, 0x100, 1, 0x10, 0, 0x10, pair_va, 0);
    ds_stack_restore(mark);
    func_020534f4(self + 0x6c, 1, 2, DS_PTR(u16, DS_ADDR(data_020eff08))[0]);
    func_0205365c(self + 0x6c, 0);
    func_02065600(self + 0x7c, 4);
    func_02065658(self + 0x7c, self + 0x6c);
    func_0206574c(self + 0x7c, 3, -1);
    func_02065600(self + 0xac, 3);
    func_02065658(self + 0xac, self + 0x6c);
    func_0206574c(self + 0xac, 3, -1);
    func_0206653c(0, 0, 1, 3, 6, 4, 0);
    DS_FIELD_W(s32, self, 0x2c, DS_FIELD_R(s32, self, 0x68) = DS_FIELD_R(s32, self, 0x10));
    DS_FIELD_W(ds_ptr, self, 0x30, self + 0x7c);
    DS_FIELD_W(ds_ptr, self, 0x34, self + 0xac);
    DS_FIELD_W(ds_ptr, self, 0x38, self + 0x6c);
    func_0207d608(self + 0x28);
}
