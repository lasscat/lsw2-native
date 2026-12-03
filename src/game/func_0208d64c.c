/* Converted from lsw2-cpp (func_0208d64c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    u16 fA;} S;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;} Byte4;

typedef struct {
    u32 x;
    u32 y;} Out;

typedef struct {
    s16 a;
    s16 b;} ShortPair;

void func_0208d64c(ds_ptr arg0_va, u8 arg1) {
    S *arg0 = (arg0_va != 0u) ? DS_PTR(S, arg0_va) : NULL;
    Out out;
    ShortPair pair;
    Byte4 bytes;
    u8 v0;
    u8 d;
    u8 q;

    if (arg0->fA == 0xffff) {
        return;
    }
    bytes.f0 = 0;
    v0       = DS_ADDR(data_020ff495)[arg0->f8 * 0x14];
    d        = DS_ADDR(data_020ff4a0)[arg0->f8 * 0x14];
    q        = (u8) (arg1 * v0) / d;
    bytes.f1 = q;
    bytes.f2 = 0x20;
    bytes.f3 = v0;
    pair.a   = 0;
    pair.b   = 0;
    func_02054c80(&out, arg0, arg0->fA, 0x10d, 1, 0xd0, 0, 0, &pair, bytes);
}
