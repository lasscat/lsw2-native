/* Converted from lsw2-cpp (func_0208aaf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;} Byte8;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

void func_0208aaf0(ds_ptr p) {
    ds_ptr out;  /* Byte8, ARM sp+0x20 */
    ds_ptr pair; /* ShortPair, ARM sp+0x1c */
    ds_ptr mark;
    s32 bytes;   /* Byte4 passed by value as func_02054c80 arg10 */
    ds_ptr p8;
    ds_ptr p10;

    mark  = ds_stack_mark();
    out   = ds_stack_alloc((u32)sizeof(Byte8));
    pair  = ds_stack_alloc((u32)sizeof(ShortPair));
    p8    = p + 8u;
    p10   = p + 0x10u;

    func_0205365c(p8, 0x40);
    func_020536a8(p8, 1);

    bytes = 0;
    DS_PTR(ShortPair, pair)->f00 = 0;
    DS_PTR(ShortPair, pair)->f02 = 0;
    func_02054c80(out, p8, 0xafc, 2, 0x40, 1, 1, 0x6f, pair, bytes);

    func_02065658(p10, p8);
    func_0206574c(p10, 3, -1);
    func_02065600(p10, 4);
    func_0206653c(0, 6, 3, 7, 7, 7, 0);

    DS_FIELD_W(u8, p, 0x89, 0xff);
    DS_FIELD_W(u8, p, 0x8c, 0xff);
    DS_FIELD_W(u32, p, 0x74, 0);

    if (DS_FIELD_R(u32, p, 0x54) == 0) {
        /* ARM 0x0464 ldrb [data_021027f8,#0x2a];
         * 0x046c ldr [data_02109358, idx, lsl #2] (stride 4);
         * 0x0470 ldrb [..,#0x6bb]; bl func_0208b76c(p, byte, 0).
         * Materialise the lsl #2 shift explicitly before the indexed load. */
        u32 idx = (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a);
        u32 row_off;
        ds_ptr row;
        u8 value;
        row_off = idx << 2;
        row = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), row_off);
        value = DS_FIELD_R(u8, row, 0x6bb);
        func_0208b76c(p, value, 0);
    }
    if (func_020917b4(DS_ADDR(data_0210930c)) >= 9 && func_020917b4(DS_ADDR(data_0210930c)) <= 14 && DS_FIELD_R(u32, p, 0x64) == 0) {
        func_0208bbd8(p);
    }
    DS_FIELD_R(u32, p, 0x78) &= ~0x14u;
    func_0208b0b8(p);
    /* ARM 0x0270 ldrh [ip=0x04000008]; 0x027c bic #3; 0x0280 orr #3;
     * 0x0284 strh [ip]. The frozen ARM MMIO sequence is empty, so no
     * DS_MMIO access is emitted here; caller-visible state is unchanged. */
    func_020601d8((s32)DS_ADDR(data_02102900), (s32)p8, 0x12a, 5, 0);
    ds_stack_restore(mark);
}
