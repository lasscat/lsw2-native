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
    Byte8 out;
    ShortPair pair;
    Byte4 bytes;
    void *p8  = p + 8;
    void *p10 = p + 0x10;

    func_0205365c(p8, 0x40);
    func_020536a8(p8, 1);

    bytes.f00 = 0;
    bytes.f01 = 0;
    bytes.f02 = 0;
    bytes.f03 = 0;
    pair.f00  = 0;
    pair.f02  = 0;
    func_02054c80(&out, p8, 0xafc, 2, 0x40, 1, 1, 0x6f, &pair, bytes);

    func_02065658(p10, p8);
    func_0206574c(p10, 3, -1);
    func_02065600(p10, 4);
    func_0206653c(0, 6, 3, 7, 7, 7, 0);

    DS_FIELD_W(u8, p, 0x89, 0xff);
    DS_FIELD_W(u8, p, 0x8c, 0xff);
    DS_FIELD_W(u32, p, 0x74, 0);

    if (DS_FIELD_R(u32, p, 0x54) == 0) {
        func_0208b76c(p, DS_ADDR(data_02109358)[DS_ADDR(data_021027f8)[0x2a]][0x6bb], 0);
    }
    if (func_020917b4(DS_ADDR(data_0210930c)) >= 9 && func_020917b4(DS_ADDR(data_0210930c)) <= 14 && DS_FIELD_R(u32, p, 0x64) == 0) {
        func_0208bbd8(p);
    }
    DS_FIELD_R(u32, p, 0x78) &= ~0x14;
    func_0208b0b8(p);
    DS_MMIO_W16(0x04000008u, (DS_MMIO_R16(0x04000008u) & ~3) | 3);
    func_020601d8(DS_ADDR(data_02102900), p8, 0x12a, 5, 0);
}
