/* Converted from lsw2-cpp (func_0209cb94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209cb94 (200 bytes). */
typedef struct Unk_0209cb94 {
    u8 unk_00[4];
    u16 unk_04;
    u8 unk_06;
    u8 unk_07[21];} Unk_0209cb94;

void func_0209cb94(ds_ptr arg0) {
    ds_ptr buf_va;
    Unk_0209cb94 *buf;

    buf_va = ds_stack_alloc(sizeof(Unk_0209cb94) * 2);
    buf = DS_PTR(Unk_0209cb94, buf_va);

    switch (DS_FIELD_R(u8, arg0, 0x8c)) {
        case 0:
            func_020b04f0(DS_ADDR(data_0210794c), 0xd, 0, 0xff);
            break;
        case 1:
            buf[1].unk_04 = func_02062ae4(0x1388);
            buf[1].unk_06 = 3;
            func_020b04f0(DS_ADDR(data_0210794c), 0xa, buf_va + (u32)sizeof(Unk_0209cb94), 0xff);
            break;
        case 2:
            buf[0].unk_04 = func_02062ae4(0x1388);
            buf[0].unk_06 = 1;
            func_020b04f0(DS_ADDR(data_0210794c), 0xa, buf_va, 0xff);
            break;
        case 3:
            func_020b04f0(DS_ADDR(data_0210794c), 0xb, 0, 0xff);
            break;
    }
}
