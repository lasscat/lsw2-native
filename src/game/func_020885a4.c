/* Converted from lsw2-cpp (func_020885a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef union {
    struct {
        u8 f00;
        u8 f01;
        u8 f02;
        u8 f03;
    };
    s32 word;
} Byte4;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00[8];} Byte8;

typedef struct {
    u8 b[30];} T30;

typedef struct {
    u32 f00;
    u8 pad04[0x0D];
    u8 f11[3];} Sub;

void func_020885a4(ds_ptr s_va, s32 i, u8 idx, s32 sel) {
    Sub *s = (s_va != 0u) ? DS_PTR(Sub, s_va) : NULL;
    T30 buf;
    Byte8 out = {0};
    ShortPair pair;
    Byte4 bytes;

    buf       = DS_GLOBAL(T30, data_020f0258);
    bytes.f00 = buf.b[idx * 6 + sel * 2];
    bytes.f01 = buf.b[idx * 6 + sel * 2 + 1];
    bytes.f02 = 6;
    bytes.f03 = 5;
    pair.f00  = s->f11[i];
    pair.f02  = 0x12;
    func_02054c80(ds_host_to_va(&out), s->f00, 0x5a0 - 0xd, 0xd, 0x5a, 0, 0, 0,
                  ds_host_to_va(&pair), bytes.word);
}
