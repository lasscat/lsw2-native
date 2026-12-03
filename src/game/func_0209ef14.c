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
    Byte8 out;
    ShortPair pair;
    Byte4 bytes;
    UnkVal y;
    UnkVal x;
    s32 i;

    func_02053ee8(DS_ADDR(data_02101b98), 3, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_020534f4((void *) (self + 0x34), 1, 0, DS_ADDR(data_020f7868)[0]);

    pair.f00  = 0;
    pair.f02  = 0;
    bytes.f00 = 0;
    bytes.f01 = 0;
    bytes.f02 = 0;
    bytes.f03 = 0;
    func_02054c80(&out, (void *) (self + 0x34), 0x3b7, 0, 0, 0x10, 0x10, 0x100, &pair, bytes);

    func_0206d6cc((void *) (self + 0x3c));
    func_0206d7fc((void *) (self + 0x3c), 1);

    for (i = 0; i < 4; i++) {
        x.v = DS_ADDR(data_020f786a)[i * 2 + 1] << 12;
        y.v = DS_ADDR(data_020f786a)[i * 2] << 12;
        func_0201ad50((void *) (self + 0x68 + i * 4), i + 0xc, (void *) DS_ADDR(data_020f7872)[i], y, x, 0, 1);
    }
}
