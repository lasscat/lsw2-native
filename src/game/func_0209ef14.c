/* Converted from lsw2-cpp (func_0209ef14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00[8];} Byte8;

typedef struct {
    u16 f00;} HalfWord;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 b[6];} Six;

typedef struct {
    u8 pad00[0x34];
    u8 pad34[0x08];
    u8 pad3c[0x2c];
    u32 f68[4];} Self;

void func_0209ef14(ds_ptr self) {
    ds_ptr out;
    ds_ptr pair;
    ds_ptr mark;
    s32 x;
    s32 y;
    u32 i;

    func_02053ee8(DS_ADDR(data_02101b98), 3, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_020534f4(self + 0x34, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020f7868), 0));

    mark = ds_stack_mark();
    pair = ds_stack_alloc(4); /* ShortPair, ARM sp+0x24 */
    out = ds_stack_alloc(8);  /* Byte8, ARM sp+0x28 */
    DS_FIELD_W(u16, pair, 0, 0);
    DS_FIELD_W(u16, pair, 2, 0);
    func_02054c80(out, self + 0x34, 0x3b7, 0, 0, 0x10, 0x10, 0x100, pair, 0);

    func_0206d6cc(self + 0x3c);
    func_0206d7fc(self + 0x3c, 1);

    for (i = 0; i < 4; i++) {
        x = (u32)DS_FIELD_R(u8, DS_ADDR(data_020f786a), (i << 1) + 1) << 12;
        y = (u32)DS_FIELD_R(u8, DS_ADDR(data_020f786a), i << 1) << 12;
        func_0201ad50(self + 0x68 + (i << 2), i + 0xc,
                      DS_ADDR(data_020f7872) + i * 6, y, x, 0, 1);
    }
    ds_stack_restore(mark);
}
